#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "astnode.h"
#include "utils.h"
#include "utlist.h"

// static int top = 0; maybe use for register stack handling

Procedure *new_procedure(char *name, Block *block) {
  Procedure *procedure = malloc(sizeof(Procedure));
  procedure->block = block;
  procedure->name = name;

  return procedure;
}

Block *new_block(VariableList *var_list_head, ProcedureList *proc_list_head,
                 StatementList *st_list_head) {
  Block *block = malloc(sizeof(Block));

  block->variable_list_head = var_list_head;
  block->procedure_list_head = proc_list_head;
  block->statement_list_head = st_list_head;

  return block;
}

void make_all_variables_const(VariableList *var_list_head) {
  if (var_list_head == NULL) {
    return;
  }
  VariableList *curr;
  DL_FOREACH(var_list_head, curr) { curr->variable->is_const = true; }
}

Variable *new_default_variable(char *name) {
  return new_variable(name, 0, false, false);
}

Variable *new_variable(char *name, int val, bool is_const,
                       bool is_initialized) {
  if (name == NULL) {
    fprintf(stderr, "Cannot create a variable with name = NULL.\n");
    return NULL;
  }

  Variable *var = malloc(sizeof(Variable));
  if (var == NULL) {
    perror("malloc");
    exit(-1);
  }

  var->name = strdup(name);
  if (var->name == NULL) {
    perror("strdup");
    free(var);
    return NULL;
  }

  var->is_const = is_const;
  var->is_initialized = is_initialized;
  var->val = val;

  return var;
}

void print_program_AST(Program *prgm) {

  printf("Program AST:\n");
  printf("Program root\n");
  print_block(prgm->main_block, 0);
}

void print_block(Block *block, int indent) {

  if (block == NULL) {
    return;
  }
  print_indent(indent);

  printf("Block\n");
  print_variable_list(block->variable_list_head, indent + 1);

  ProcedureList *curr_proc;
  DL_FOREACH(block->procedure_list_head, curr_proc) {
    print_indent(indent + 1);

    printf("procedure %s\n", curr_proc->procedure->name);
    print_block(curr_proc->procedure->block, indent + 1);
  }

  // print statement list
  if (block->statement_list_head == NULL) {
    print_indent(indent + 1);
    printf("no statements\n");
  } else {
    StatementList *curr_st;
    DL_FOREACH(block->statement_list_head, curr_st) {
      print_statement(curr_st->statement, indent + 1);
    }
  }
}

void print_variable_list(VariableList *list_head, int indent) {
  for (int i = 0; i < indent; i++)
    printf("  ");

  if (list_head == NULL) {
    printf("Variable list was null\n");
    return;
  }

  printf("Variable list:\n");
  VariableList *curr;
  DL_FOREACH(list_head, curr) { print_variable(curr->variable, indent + 1); }
}

void print_variable(Variable *var, int indent) {
  if (var == NULL) {
    return;
  }

  for (int i = 0; i < indent; i++)
    printf("  ");

  printf("%-15s = %-10d %6s %10s\n", var->name, var->val,
         var->is_const ? "const" : "",
         var->is_initialized ? "initialized" : "uninitialized");
}

void free_variable(Variable *var) {
  // owns name char
  free(var->name);
  free(var);
}

void free_variable_list(VariableList *list_head) {
  // the list owns Variables and list nodes
  VariableList *curr, *tmp;
  DL_FOREACH_SAFE(list_head, curr, tmp) {
    DL_DELETE(list_head, curr);

    free_variable(curr->variable);
    free(curr);
  }
}

void free_procedure(Procedure *procedure) {
  free(procedure->name);
  free_block(procedure->block);
  free(procedure);
}

void free_procedure_list(ProcedureList *list_head) {
  ProcedureList *curr, *tmp;
  DL_FOREACH_SAFE(list_head, curr, tmp) {
    DL_DELETE(list_head, curr);

    free_procedure(curr->procedure);
    free(curr);
  }
}

void free_block(Block *block) {
  free_variable_list(block->variable_list_head);
  free_procedure_list(block->procedure_list_head);
  free_statement_list(block->statement_list_head);
  free(block);
}

void free_string_list(StringList *list_head) {
  // the list owns strings and list nodes
  StringList *curr, *tmp;
  DL_FOREACH_SAFE(list_head, curr, tmp) {
    DL_DELETE(list_head, curr);

    free(curr->string);
    free(curr);
  }
}

void free_program_AST(Program *prgm) {

  free_block(prgm->main_block);
  free(prgm);
}
