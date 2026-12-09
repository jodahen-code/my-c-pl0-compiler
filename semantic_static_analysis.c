#include "semantic_static_analysis.h"
#include "block.h"
#include "condition.h"
#include "expression.h"
#include "procedure.h"
#include "statement.h"
#include "uthash.h"
#include "utlist.h"
#include "variable.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SymbolTable *new_symbol_table_from_block(Block *block,
                                         SymbolTable *outer_scope);
bool is_ident_already_defined(SymbolTable *table, Identifier ident);
bool static_type_analysis(Program *program, SymbolTable *root_table);
bool static_type_check_block(Block *block, SymbolTable *table);
bool static_type_check_statement(Statement *st, SymbolTable *table);
Type get_typeof_expression(Expression *exp);
Type eval_expression(Expression *exp, SymbolTable *table);
bool eval_condition(Condition *cond, SymbolTable *table);

VariableHashEntry *find_var_in_scope(SymbolTable *table, Identifier ident);
ProcHashEntry *find_proc_in_scope(SymbolTable *table, Identifier ident);

SymbolTable *new_symbol_table_from_program_ast(Program *program) {
  return new_symbol_table_from_block(program->main_block, NULL);
}

SymbolTable *new_symbol_table_from_block(Block *block,
                                         SymbolTable *outer_scope) {
  SymbolTable *local_table = malloc(sizeof(SymbolTable));
  local_table->outer_scope = outer_scope;
  local_table->procedures_hashmap = NULL;
  local_table->variables_hashmap = NULL;

  // AST stuff
  VariableList *curr_var, *var_list_head = block->variable_list_head;
  ProcedureListNode *curr_proc, *proc_list_head = block->procedure_list_head;

  // hash stuff
  VariableHashEntry *new_var_entry;
  ProcHashEntry *new_proc_entry;

  Identifier ident;
  bool ret;

  // add a new variable entry to symbol table for each variable in block
  // and search for redefinitions
  DL_FOREACH(var_list_head, curr_var) {
    ident = curr_var->variable->name;

    ret = is_ident_already_defined(local_table, ident);
    if (ret == true) {
      printf("Redefinition in Block:\n");
      print_block(block, 0);
      return NULL;
    }

    new_var_entry = malloc(sizeof(*new_var_entry));
    if (new_var_entry == NULL) {
      perror("malloc");
      return NULL;
    }

    new_var_entry->name = strdup(curr_var->variable->name); // copy
    new_var_entry->is_const = curr_var->variable->is_const;
    new_var_entry->is_initialized = curr_var->variable->is_initialized;
    new_var_entry->type = curr_var->variable->type;
    new_var_entry->as = curr_var->variable->as;

    HASH_ADD_KEYPTR(hh, local_table->variables_hashmap, new_var_entry->name,
                    strlen(new_var_entry->name), new_var_entry);
  }

  // add a new procedure entry to symbol table for each procedure in block
  DL_FOREACH(proc_list_head, curr_proc) {
    ident = curr_proc->procedure->name;

    ret = is_ident_already_defined(local_table, ident);
    if (ret == true) {
      printf("Redefinition in Block:\n");
      print_block(block, 0);
      return NULL;
    }

    new_proc_entry = malloc(sizeof(*new_proc_entry));
    if (new_proc_entry == NULL) {
      perror("malloc");
      exit(-1);
    }

    new_proc_entry->name = strdup(ident); // copy

    // give reference to outer scope
    new_proc_entry->local_table =
        new_symbol_table_from_block(curr_proc->procedure->block, local_table);

    HASH_ADD_KEYPTR(hh, local_table->procedures_hashmap, new_proc_entry->name,
                    strlen(new_proc_entry->name), new_proc_entry);
  }
  return local_table;
}

bool is_ident_already_defined(SymbolTable *table, Identifier ident) {

  SymbolTable *curr_table = table;

  VariableHashEntry *existing_var_entry = find_var_in_scope(table, ident);
  if (existing_var_entry != NULL) {
    fprintf(stderr, "A Variable \"%s\" was already defined previously\n",
            ident);
    return true;
  }
  ProcHashEntry *existing_proc_entry = find_proc_in_scope(table, ident);
  if (existing_proc_entry != NULL) {
    fprintf(stderr, "A Procedure \"%s\" was already defined previously\n",
            ident);
    return true;
  }

  return false;
}

VariableHashEntry *find_var_in_scope(SymbolTable *table, Identifier ident) {
  SymbolTable *curr_table = table;
  VariableHashEntry *existing_var_entry = NULL;

  while (curr_table != NULL) {

    HASH_FIND_STR(curr_table->variables_hashmap, ident, existing_var_entry);
    if (existing_var_entry != NULL) {
      return existing_var_entry;
    }

    curr_table = curr_table->outer_scope;
  }
  return NULL;
}

ProcHashEntry *find_proc_in_scope(SymbolTable *table, Identifier ident) {
  SymbolTable *curr_table = table;
  ProcHashEntry *existing_proc_entry = NULL;

  while (curr_table != NULL) {
    HASH_FIND_STR(curr_table->procedures_hashmap, ident, existing_proc_entry);
    if (existing_proc_entry != NULL) {
      return existing_proc_entry;
    }

    curr_table = curr_table->outer_scope;
  }
  return NULL;
}

void free_symbol_table(SymbolTable *table) {
  if (!table)
    return;

  // Free variable entries
  VariableHashEntry *var_entry, *tmp_var;
  HASH_ITER(hh, table->variables_hashmap, var_entry, tmp_var) {
    HASH_DEL(table->variables_hashmap, var_entry);
    // name is the only owned heap data
    free(var_entry->name);
    free(var_entry);
  }

  // Free procedure entries and recursively free their symbol tables
  ProcHashEntry *proc_entry, *tmp_proc;
  HASH_ITER(hh, table->procedures_hashmap, proc_entry, tmp_proc) {
    HASH_DEL(table->procedures_hashmap, proc_entry);
    // name is owned
    free(proc_entry->name);
    // recursively free the procedure's local symbol table
    free_symbol_table(proc_entry->local_table);
    free(proc_entry);
  }

  // Free itself
  free(table);
}

void print_symbol_table(SymbolTable *table, int indent) {
  if (!table) {
    printf("%*sNULL symbol table\n", indent, "");
    return;
  }

  // Print outer scope info
  if (table->outer_scope) {
    printf("%*sSymbol Table (scope level %d):\n", indent, "", indent / 2);
  } else {
    printf("%*sGlobal Symbol Table:\n", indent, "");
  }

  // Print variables
  VariableHashEntry *var_entry, *tmp_var;
  HASH_ITER(hh, table->variables_hashmap, var_entry, tmp_var) {
    switch (var_entry->type) {
    case TYPE_INT: {
      printf("%*s  Variable: %s (%s%stype: %s) value: %d\n", indent, "",
             var_entry->name, var_entry->is_const ? "const, " : "",
             var_entry->is_initialized ? "initialized, " : "",
             get_type_name(var_entry->type), var_entry->as.int_val);
      break;
    }
    default:
      break;
    }
  }

  // Print procedures
  ProcHashEntry *proc_entry, *tmp_proc;
  HASH_ITER(hh, table->procedures_hashmap, proc_entry, tmp_proc) {
    printf("%*s  Procedure: %s\n", indent, "", proc_entry->name);
    print_symbol_table(proc_entry->local_table, indent + 2);
  }
}

//// in general it is assumed that program is the program AST with valid
/// pointers everywhere since it was built by a parser.
SymbolTable *semantic_static_analysis(Program *program) {
  bool ret;
  if (program == NULL) {
    printf("Program AST is null. Can't do any static semantic checks\n");
    return NULL;
  }

  // 1. create the symbol table
  // fails, if there was a redefinition of an ident
  SymbolTable *table = new_symbol_table_from_block(program->main_block, NULL);
  if (table == NULL) {
    return NULL;
  }

  // 2. Run all type checks
  ret = static_type_analysis(program, table);
  if (ret == false) {
    return NULL;
  }

  return table;
}

// run through all expressions and statements of each block
// for each check types are correct / whether the semantics are correct
bool static_type_analysis(Program *program, SymbolTable *root_table) {
  bool ret = static_type_check_block(program->main_block, root_table);
  if (ret == false) {
    return false;
  }
  return true;
}

bool static_type_check_block(Block *block, SymbolTable *table) {
  StatementListNode *curr_st_node;
  ProcedureListNode *curr_proc_node;
  SymbolTable *sub_table;
  Procedure *curr_proc;
  ProcHashEntry *proc_hash_entry;
  bool ret;

  // iterate through all statements and check them all
  DL_FOREACH(block->statement_list_head, curr_st_node) {
    ret = static_type_check_statement(curr_st_node->statement, table);
    if (ret == false) {
      return false;
    }
  }

  // then iterate through all the subblocks via procedurelist and recursively
  // call this fn
  DL_FOREACH(block->procedure_list_head, curr_proc_node) {
    curr_proc = curr_proc_node->procedure;

    // find this procedure's local symbol table
    HASH_FIND_STR(table->procedures_hashmap, curr_proc->name, proc_hash_entry);
    if (proc_hash_entry == NULL) {
      printf("Fatal error. A procedure inside the AST could not be found "
             "inside the symbol table. Maybe the symbol table was not built "
             "with this AST?\n");
      return false;
    }
    sub_table = proc_hash_entry->local_table;

    // recursive check here
    ret = static_type_check_block(curr_proc->block, sub_table);
    if (ret == false) {
      return false;
    }
  }

  return true;
}

// Print the exact error at the leaf location
bool static_type_check_statement(Statement *st, SymbolTable *table) {
  char *var_name;
  Expression *exp;
  int ret;

  switch (st->type) {
  case STATEMENT_PRINT_EXPRESSION_VAL: {
    // just check expression has a valid type
    exp = st->u.exp;

    Type exp_type = eval_expression(exp, table);
    if (exp_type == TYPE_UNDEFINED) {
      return false;
    }

    break;
  }
  case STATEMENT_GET_INPUT: {
    var_name = st->u.var_name;

    // check whether variable exists in symbol table. get its info
    // has to be not const!
    VariableHashEntry *var = find_var_in_scope(table, var_name);
    if (var == NULL) {
      printf("The variable \"%s\" could not be found in statement.\n",
             var_name);
      print_statement(st, 0);
      return false;
    } else if (var->is_const) {
      printf("Can't read to const %s in statement:\n", var_name);
      print_statement(st, 0);
      return false;
    }

    break;
  }
  case STATEMENT_PRINT_STR: {
    // Maybe later check for valid string???!
    break;
  }
  case STATEMENT_ASSIGN_VAR: {
    var_name = st->u.assign_statement.var_name;
    exp = st->u.assign_statement.exp;

    // check whether variable exists in symbol table. get its info
    // can't be const
    VariableHashEntry *var = find_var_in_scope(table, var_name);
    if (var == NULL) {
      printf("The variable %s could not be found in statement.\n", var_name);
      print_statement(st, 0);
      return false;
    } else if (var->is_const) {

      printf("Can't assign to const %s in statement:\n", var_name);
      print_statement(st, 0);
      return false;
    }

    // type check the expression
    Type exp_type = eval_expression(exp, table);
    if (exp_type == TYPE_UNDEFINED) {
      return false;
    }

    if (var->type != exp_type) {
      printf("In assign statement. Type of var: %s ont equal to type of "
             "expression: %s.\n",
             get_type_name(var->type), get_type_name(exp_type));
      print_statement(st, 0);
      return false;
    }
    break;
  }
  case STATEMENT_CALL_PROC: {
    char *proc_name = st->u.procedure_name;

    ProcHashEntry *proc = find_proc_in_scope(table, proc_name);
    if (proc == NULL) {
      printf("The procedure %s could not be found in scope in statement.\n",
             proc_name);
      print_statement(st, 0);
      return false;
    }

    break;
  }
  case STATEMENT_IF:
  case STATEMENT_WHILE: {
    Condition *cond = st->u.control_flow.condition;
    StatementListNode *curr_st_node,
        *nested_st_head = st->u.control_flow.statement_list;

    // check condition
    ret = eval_condition(cond, table);
    // something inside condition went wrong and was logged there
    if (ret == false) {
      return false;
    }

    // check each statement inside the controll structure
    DL_FOREACH(nested_st_head, curr_st_node) {
      ret = static_type_check_statement(curr_st_node->statement, table);
      if (ret == false) {
        return false;
      }
    }
    break;
  }
  };

  return true;
}

Type eval_expression(Expression *exp, SymbolTable *table) {
  Type left, right, t;
  switch (exp->type) {
  case BINARY_EXPRESSION: {
    left = eval_expression(exp->u.binary.left, table);
    right = eval_expression(exp->u.binary.right, table);

    // a type check failed inside one of the expressions
    // it was logged there
    if (left == TYPE_UNDEFINED || right == TYPE_UNDEFINED) {
      return TYPE_UNDEFINED;
    }

    if (left != right) {
      printf("In binary expression: \n");
      print_expression(exp, 0);
      printf("Type mismatch. left has type %s but right has type %s.\n",
             get_type_name(left), get_type_name(right));
      return TYPE_UNDEFINED;
    }

    // from here on left and right are equal
    return left;
  }

  case UNARY_EXPRESSION: {
    right = eval_expression(exp->u.unary.exp, table);

    if (right == TYPE_UNDEFINED) {
      return TYPE_UNDEFINED;
    }

    // the type of any unary operation on an expressoin is the type of the
    // expression
    return right;
  }
  case VARIABLE_EXPRESSION: {
    char *var_name = exp->u.var_name;

    // check whether variable exists in symbol table. get its info
    VariableHashEntry *var = find_var_in_scope(table, var_name);
    if (var == NULL) {
      printf("The variable \"%s\" could not be found in scope in expression:\n",
             var_name);
      print_expression(exp, 0);
      return false;
    }

    return var->type;
  }
  case INT_LITERTAL_EXPRESSION: {
    return TYPE_INT;
  }
  }

  return TYPE_UNDEFINED;
}

bool eval_condition(Condition *cond, SymbolTable *table) {
  Type left, right, odd_exp_type;

  switch (cond->op) {
    // odd condition is the only unary boolean operation
    // only one expression was set. the other was null.
    // If there would be more unary ones it should be considered to change the
    // condition struct to hold a union
  case BOOL_OP_ODD: {
    odd_exp_type =
        eval_expression(cond->left == NULL ? cond->right : cond->left, table);

    // something in expression was wrongly typed and the reason was logged there
    if (odd_exp_type == TYPE_UNDEFINED) {
      return false;
    }

    if (odd_exp_type != TYPE_INT) {
      printf("In condition: \n");
      print_condition(cond, 0);
      printf("Type mismatch. The expressions type is %s.\n",
             get_type_name(odd_exp_type));
      printf("This compiler can only evaluate Odd with the int type\n");
      return false;
    }
    break;
  }
  default: {
    left = eval_expression(cond->left, table);
    right = eval_expression(cond->right, table);

    if (left == TYPE_UNDEFINED || right == TYPE_UNDEFINED) {
      return false;
    }

    if (right != left) {

      printf("In condition: \n");
      print_condition(cond, 0);

      printf("Type mismatch. left has type %s but right has type %s.\n",
             get_type_name(left), get_type_name(right));
      return false;
    }

    // from here right and left are equal
    if (left != TYPE_INT) {
      printf("In condition: \n");
      print_condition(cond, 0);
      printf("Type mismatch. left has type %s and right has type %s.\n",
             get_type_name(left), get_type_name(right));
      printf("This compiler can only evaluate comparisons between int types\n");
      return false;
    }
  }
  }

  return true;
}
