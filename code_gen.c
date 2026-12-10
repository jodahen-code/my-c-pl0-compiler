

#include "code_gen.h"
#include "block.h"
#include "code.h"
#include "condition.h"
#include "dyn_arr.h"
#include "expression.h"
#include "procedure.h"
#include "semantic_static_analysis.h"
#include "statement.h"
#include "uthash.h"
#include "utlist.h"
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#define PL0_BYTES_FOR_INT 4
#define CL0_ADDR_SPACE_BYTES 4
#define JMP_CMD_SIZE 3
#define JNOT_CMD_SIZE 3
#define ENTRY_PROC_CMD_SIZE 7
#define RETURN_PROC_CMD_SIZE 1

void append_var_val_push(DynArr *arr, uint16_t stackoffset,
                         uint16_t var_proc_index, uint16_t curr_proc_index);

static uint16_t proc_count;
static uint16_t const_count;

typedef struct IntToUInt16Lookup {
  int key;
  uint16_t value;
  UT_hash_handle hh; /* must be present */
} IntToUInt16Lookup;

static IntToUInt16Lookup *const_val_to_index_lookup;

// should not be necessary, since we insert in order of const index but lets
// just have a go
int int_to_uint16_lookup_sort(void *a, void *b) {
  uint16_t x = *(uint16_t *)a;
  uint16_t y = *(uint16_t *)b;

  return (x > y) - (x < y);
}

uint16_t get_const_val_index(int val) {
  IntToUInt16Lookup *entry;

  HASH_FIND_INT(const_val_to_index_lookup, &val, entry);
  if (entry != NULL) {
    return entry->value;
  }

  entry = malloc(sizeof(*entry));
  if (entry == NULL) {
    perror("malloc");
    exit(-1);
  }

  entry->key = val;

  // here is the const index increment logic
  entry->value = const_count;
  const_count++;

  HASH_ADD_INT(const_val_to_index_lookup, key, entry);

  return entry->value;
}

void free_int_to_uint16_lookup(IntToUInt16Lookup *lookup) {
  IntToUInt16Lookup *curr, *tmp;
  HASH_ITER(hh, lookup, curr, tmp) {
    HASH_DEL(lookup, curr);
    free(curr);
  }
}

void append_byte(DynArr *arr, char b) { dyn_arr_append(arr, &b); }

void append_uint16(DynArr *arr, uint16_t i) {
  append_byte(arr, i & 0xFF);
  append_byte(arr, (i >> 8) & 0xFF);
}

void append_uint32(DynArr *arr, uint32_t i) {
  append_byte(arr, i & 0xFF);
  append_byte(arr, (i >> 8) & 0xFF);
  append_byte(arr, (i >> 16) & 0xFF);
  append_byte(arr, (i >> 24) & 0xFF);
}

void append_binary_exp_op(DynArr *arr, BinaryOp op) {
  switch (op) {

  case BIN_OP_MUL: {
    append_byte(arr, Mult);
    break;
  }
  case BIN_OP_DIV: {
    append_byte(arr, Div);
    break;
  }
  case BIN_OP_ADD: {
    append_byte(arr, Add);
    break;
  }
  case BIN_OP_SUB: {
    append_byte(arr, Sub);
    break;
  }
  }
}

void append_binary_bool_op(DynArr *arr, BoolOp op) {
  switch (op) {
  case BOOL_OP_EQUALS: {
    append_byte(arr, cmpEQ);
    break;
  }
  case BOOL_OP_NOT_EQUALS: {
    append_byte(arr, cmpNE);
    break;
  }
  case BOOL_OP_LOWER: {
    append_byte(arr, cmpLT);
    break;
  }
  case BOOL_OP_GREATER: {
    append_byte(arr, cmpGT);
    break;
  }
  case BOOL_OP_LOWER_EQ: {
    append_byte(arr, cmpLE);
    break;
  }
  case BOOL_OP_GREATER_EQ: {
    append_byte(arr, cmpGE);
    break;
  }
  default:
    break;
  }
}

void append_unary_exp_op(DynArr *arr, UnaryOp op) {
  switch (op) {
  case U_OP_MINUS: {
    append_byte(arr, vzMinus);
    break;
  }
  case U_OP_PLUS: {
    // +expression is equal to just expression.
    // So don't do anythin
    break;
  }
  }
}

DynArr *generate_code_from_expression(Expression *exp, SymbolTable *table) {
  DynArr *gen = new_dyn_arr(sizeof(char), 8);
  switch (exp->type) {
  case BINARY_EXPRESSION: {
    // generate code for left expression -> will yield a value to the stack
    // generate code for right expression -> will yield a value to the stack
    // append the binary operation

    gen = dyn_arr_concat(
        gen, generate_code_from_expression(exp->u.binary.left, table));
    gen = dyn_arr_concat(
        gen, generate_code_from_expression(exp->u.binary.right, table));
    append_binary_exp_op(gen, exp->u.binary.op);
    break;
  }
  case UNARY_EXPRESSION: {
    // generate code for the expression
    // append the unary operation
    gen = dyn_arr_concat(
        gen, generate_code_from_expression(exp->u.unary.exp, table));
    append_unary_exp_op(gen, exp->u.unary.op);
    break;
  }
  case VARIABLE_EXPRESSION: {
    // Push the value of the variable onto the stack
    VariableHashEntry *entry = find_var_in_scope(table, exp->u.var_name);
    uint16_t stackoffset = entry->addr.proc_addr.stack_offset;
    uint16_t proc_index = entry->addr.proc_addr.proc_index;

    append_var_val_push(gen, stackoffset, proc_index, table->proc_index);
    break;
  }
  case INT_LITERTAL_EXPRESSION: {
    // get the const index of this Int literal
    // append push const with const index parameter
    uint16_t index = get_const_val_index(exp->u.int_val);
    append_byte(gen, puConst);
    append_uint16(gen, index);
    break;
  }
  }

  return gen;
}

DynArr *generate_code_from_condition(Condition *cond, SymbolTable *table) {
  DynArr *gen = new_dyn_arr(sizeof(char), 8);
  switch (cond->op) {
    // NOTE:
    // odd condition is the only unary boolean operation
    // only one expression was set. the other was null.
    // If there would be more unary ones it should be considered to change the
    // condition struct to hold a union
  case BOOL_OP_ODD: {
    // generate code for expression
    // append the odd command
    gen = dyn_arr_concat(
        gen, generate_code_from_expression(
                 cond->left == NULL ? cond->right : cond->left, table));
    append_byte(gen, odd);
    break;
  }
  default: {
    // generate code for left expression -> will yield a value to the stack
    // generate code for right expression -> will yield a value to the stack
    // append the binary boolean operation (own fn)
    gen = dyn_arr_concat(gen, generate_code_from_expression(cond->left, table));
    gen =
        dyn_arr_concat(gen, generate_code_from_expression(cond->right, table));
    append_binary_bool_op(gen, cond->op);
    break;
  }
  }
  return gen;
}

// finds  whether the variable is local, global or main and
// generates the according commands to push the addr of a variable
void append_var_adr_push(DynArr *arr, uint16_t stackoffset,
                         uint16_t var_proc_index, uint16_t curr_proc_index) {
  if (var_proc_index == curr_proc_index) {
    // var is local
    append_byte(arr, puAdrVrLocl);
    append_uint16(arr, stackoffset);
  } else if (var_proc_index == 0) {
    // var is main
    append_byte(arr, puAdrVrMain);
    append_uint16(arr, stackoffset);
  } else {
    // var is global
    append_byte(arr, puAdrVrGlob);
    append_uint16(arr, stackoffset);
    append_uint16(arr, var_proc_index);
  }
}

void append_var_val_push(DynArr *arr, uint16_t stackoffset,
                         uint16_t var_proc_index, uint16_t curr_proc_index) {
  if (var_proc_index == curr_proc_index) {
    // var is local
    append_byte(arr, puValVrLocl);
    append_uint16(arr, stackoffset);
  } else if (var_proc_index == 0) {
    // var is main
    append_byte(arr, puValVrMain);
    append_uint16(arr, stackoffset);
  } else {
    // var is global
    append_byte(arr, puValVrGlob);
    append_uint16(arr, stackoffset);
    append_uint16(arr, var_proc_index);
  }
}

DynArr *generate_code_from_statement_list(StatementListNode *list_head,
                                          SymbolTable *table) {
  DynArr *gen = new_dyn_arr(sizeof(char), 8);
  StatementListNode *st_element;
  DL_FOREACH(list_head, st_element) {
    Statement st = *st_element->statement;
    switch (st.type) {
    case STATEMENT_PRINT_EXPRESSION_VAL: {
      // the expression will generate a value on the stack, which will be
      // printed by putVal
      DynArr *exp_gen = generate_code_from_expression(st.u.exp, table);
      gen = dyn_arr_concat(gen, exp_gen);
      append_byte(gen, putVal);
      break;
    }
    case STATEMENT_GET_INPUT: {
      // Get address of var.
      // Push the address onto the stack
      // getVal reads into the addr

      VariableHashEntry *entry = find_var_in_scope(table, st.u.var_name);
      uint16_t stackoffset = entry->addr.proc_addr.stack_offset;
      uint16_t proc_index = entry->addr.proc_addr.proc_index;

      append_var_adr_push(gen, stackoffset, proc_index, table->proc_index);
      append_byte(gen, getVal);
      break;
    }
    case STATEMENT_PRINT_STR: {
      // putstr and then the bytes of the string finishing with the \0
      append_byte(gen, putStrg);
      char *str_to_print = st.u.str_to_print;
      for (int i = 0; i < strlen(str_to_print); i++) {
        append_byte(gen, str_to_print[i]);
      }
      append_byte(gen, 0);
      break;
    }
    case STATEMENT_ASSIGN_VAR: {

      VariableHashEntry *entry =
          find_var_in_scope(table, st.u.assign_statement.var_name);
      uint16_t stackoffset = entry->addr.proc_addr.stack_offset;
      uint16_t proc_index = entry->addr.proc_addr.proc_index;

      append_var_adr_push(gen, stackoffset, proc_index, table->proc_index);
      DynArr *exp_gen =
          generate_code_from_expression(st.u.assign_statement.exp, table);
      gen = dyn_arr_concat(gen, exp_gen);
      append_byte(gen, storeVal);
      break;
    }
    case STATEMENT_CALL_PROC: {
      // call with the proc index which can be found in the symbol table of the
      // procedure to call
      append_byte(gen, call);
      char *proc_name = st.u.procedure_name;
      // NOTE: cannot be NULL if called after semantic_static_analysis
      ProcHashEntry *entry = find_proc_in_scope(table, proc_name);
      assert(entry != NULL);
      append_uint16(gen, entry->local_table->proc_index);
      break;
    }
    case STATEMENT_IF: {
      // generate condition code
      // generate the statement code for the statements for when the condition
      // is true
      // with the size of that statement gen, append a jmp command to the
      // condition code that skips all these statements if condition is not true
      // then append the statement gen

      gen = dyn_arr_concat(gen, generate_code_from_condition(
                                    st.u.control_flow.condition, table));

      DynArr *if_st = generate_code_from_statement_list(
          st.u.control_flow.statement_list, table);

      append_byte(gen, jnot);
      append_uint16(gen, if_st->size);
      gen = dyn_arr_concat(gen, if_st);
      break;
    }
    case STATEMENT_WHILE: {
      // 1. generate condition code
      // 2. generate the statement code for the statements if the condition is
      // true
      // 3. with the size of that statement gen, append a jmp command to the
      // condition code, that skips all the statement code AND one jmp Command
      // if the condition is false
      // 4. Append the statement
      // 5. Append the extra jmp command, that offsets back to the start of the
      // condition, using the size of the statements, the size of the first jmp
      // and the size of the condition

      DynArr *cond =
          generate_code_from_condition(st.u.control_flow.condition, table);
      uint16_t cond_size = cond->size;
      gen = dyn_arr_concat(gen, cond);

      DynArr *while_st = generate_code_from_statement_list(
          st.u.control_flow.statement_list, table);

      append_byte(gen, jnot);
      // jnot over statement bytes + jmp command bytes
      append_uint16(gen, while_st->size + JMP_CMD_SIZE);

      gen = dyn_arr_concat(gen, while_st);

      append_byte(gen, jmp);
      // jmp back the sum of all previous
      append_uint16(
          gen, -(JMP_CMD_SIZE + while_st->size + JNOT_CMD_SIZE + cond_size));

      break;
    }
    case STATEMENT_REPEAT_UNTIL: {
      // 1. append statement code first
      // 2. append condition code
      // 3. append a jnot that jmps all the way to the start of the statement
      // code (statemnt bytes + condition bytes + jnot bytes), so jumps back as
      // long as the condition is false.
      DynArr *cond =
          generate_code_from_condition(st.u.control_flow.condition, table);
      DynArr *repeat_until_st = generate_code_from_statement_list(
          st.u.control_flow.statement_list, table);
      uint16_t cond_size = cond->size;
      uint16_t st_size = repeat_until_st->size;

      gen = dyn_arr_concat(gen, repeat_until_st);
      gen = dyn_arr_concat(gen, cond);

      append_byte(gen, jnot);
      append_uint16(gen, -(JNOT_CMD_SIZE + cond_size + st_size));
      break;
    }
    }
  }

  return gen;
}

void append_entry_proc(DynArr *arr, uint16_t size, uint16_t index,
                       uint16_t var_capacity) {
  append_byte(arr, entryProc);
  append_uint16(arr, size);
  append_uint16(arr, index);
  append_uint16(arr, var_capacity);
}

// Returns an array of bytes with the cl0 code for a procedure.
// Using the AST Block to access all statements and all subprocedure blocks.
// Using the SymbolTable of the procedure to have access to Symbols in scope
// with address information
// The order is as follows:
// 1. Set this procedures index in the SymbolTable
// 2. Iterate through all local variables. Assign Stackoffset addresses to each
// and save the procedure index as well for global lookup. If const, then assign
// a const index. doesnt return NULL ever Only panics on grievous errors
// 3. Generate code for all subprocedures, because each could be called in this
// procedures statement list. So each subprocedure first needs an index. We
// don't need to generate code yet of course, we just  need the procedure
// indexes, but for convenience we'll use recursive gen.
// 4. Generate the Code for this procedures statement list.
// 5. Use the size of the Code of the statement list. Generate the Entryproc
// header and append the code of the statement list.
// 6. Append returnproc
//
DynArr *generate_code_for_proc(Block *proc_block, SymbolTable *table) {
  DynArr *gen = new_dyn_arr(sizeof(char), 8);

  // set procedure index. Then update for next
  table->proc_index = proc_count;
  if (proc_count == UINT16_MAX) {
    fprintf(
        stderr,
        "Reached maximum allowed amount of procedures. Can't allow more.\n");
    exit(-3);
  }
  proc_count++;

  // go through the variables in the local table
  // for const variables:
  //	- get the int val
  //	- get address to this const value from const addr hashtable OR if value
  // not in const addr hash table yet, then add a new entry and return the const
  // index
  //	- Write the const index to the addr unions const_index in the variable
  // entry of the SymbolTable for later lookup
  // for local variables
  //	- give each a stackoffset address and increment for next local variable
  // with own size in Bytes of variable 	Where TYPE_INT needs 4 Bytes
  uint16_t stackoffset = 0;
  uint16_t var_count = 0;
  VariableHashEntry *var_entry;
  for (var_entry = table->variables_hashmap; var_entry != NULL;
       var_entry = var_entry->hh.next) {
    if (var_entry->is_const) {
      var_entry->addr.const_index = get_const_val_index(var_entry->as.int_val);
    } else {
      var_count++;
      var_entry->addr.proc_addr.stack_offset = stackoffset;
      // save the procedure index of where this variable was declared. We need
      // this for push global var
      var_entry->addr.proc_addr.proc_index = table->proc_index;
      switch (var_entry->type) {
      case TYPE_INT: {
        stackoffset += PL0_BYTES_FOR_INT;
        break;
      }
      default:
        break;
      }
    }
  }
  // var count finished so set it
  table->amount_local_variables = var_count;

  // generate code for all sub procedures
  // unfortunately we need to traverse the AST AND the symboltable
  // Because as we generate code for a procedure of the AST, we need the
  // SymbolTable for that procedure
  ProcHashEntry *proc_entry;
  ProcedureListNode *curr_proc;
  DL_FOREACH(proc_block->procedure_list_head, curr_proc) {
    // get corresponding local symbol table of proc
    HASH_FIND_STR(table->procedures_hashmap, curr_proc->procedure->name,
                  proc_entry);

    // generate code for each sub prco
    DynArr *sub_proc_gen = generate_code_for_proc(curr_proc->procedure->block,
                                                  proc_entry->local_table);

    gen = dyn_arr_concat(gen, sub_proc_gen);
  }

  // from here on out all variables and procedures in scope have correct
  // addresses / indexes
  // we are ready to generate code from the block's statement list
  // We get the list first to get the parameters for entryProc
  DynArr *st_list_gen =
      generate_code_from_statement_list(proc_block->statement_list_head, table);

  // Write entryProc to gen.
  // Size is:
  //   Entryprocbytes + statements bytes + ReturnProc byte
  table->proc_size_bytes =
      ENTRY_PROC_CMD_SIZE + st_list_gen->size + RETURN_PROC_CMD_SIZE;
  // stackoffset points to the next free index of the procedures stackspace
  // which is consequently equal the amount of Bytes needed for all local
  // variables
  append_entry_proc(gen, table->proc_size_bytes, table->proc_index,
                    stackoffset);

  // write statement list generated code to gen
  gen = dyn_arr_concat(gen, st_list_gen);

  append_byte(gen, retProc);

  return gen;
}

static void write_cl0_file(DynArr *generated_cl0, const char *output_filename) {
  FILE *f = fopen(output_filename, "wb");
  if (f == NULL) {
    perror("fopen");
    exit(-2);
  }
  fwrite(generated_cl0->elements, 1, generated_cl0->size * generated_cl0->esize,
         f);
  fclose(f);
}

void generate_code(Program *program, SymbolTable *table,
                   const char *output_filename) {
  if (program == NULL || table == NULL) {
    printf("Could not generate any code. program or symbol table was null");
    return;
  }

  proc_count = 0;
  const_val_to_index_lookup = NULL;
  const_count = 0;
  DynArr *generated_cl0 = new_dyn_arr(sizeof(char), 8);

  // get generated code for every procedure.
  // this also initializes:
  // - proc_count
  // - const_val_to_index_lookup
  DynArr *main_proc_gen = generate_code_for_proc(program->main_block, table);

  // ready for generating full cl0 code
  // Append the Amount of procedures
  append_uint16(generated_cl0, proc_count);
  // and the address space length to the very start of generated_cl0
  append_uint16(generated_cl0, CL0_ADDR_SPACE_BYTES);

  // concat the procedure code
  generated_cl0 = dyn_arr_concat(generated_cl0, main_proc_gen);

  // AND append All available const values
  // IMPORTANT: It is assumed they are all of TYPE_INT
  // NOTE: The iter is in entry insertion order. That is in the order of
  // increasing const index address. Which is exactly what we want. So no sort
  // is needed.
  IntToUInt16Lookup *curr, *tmp;
  HASH_ITER(hh, const_val_to_index_lookup, curr, tmp) {
    append_uint32(generated_cl0, curr->key);
  }

  write_cl0_file(generated_cl0,
                 output_filename == NULL ? "out.cl0" : output_filename);
  free_int_to_uint16_lookup(const_val_to_index_lookup);
}
