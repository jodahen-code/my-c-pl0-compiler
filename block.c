#include <stdio.h>
#include <stdlib.h>

#include "utlist.h"
#include "block.h"
#include "procedure.h"
#include "utils.h"

Block *new_block(VariableList *var_list_head, ProcedureList *proc_list_head,
                 StatementList *st_list_head) {
  Block *block = malloc(sizeof(Block));

  block->variable_list_head = var_list_head;
  block->procedure_list_head = proc_list_head;
  block->statement_list_head = st_list_head;

  return block;
}

void free_block(Block *block) {
  free_variable_list(block->variable_list_head);
  free_procedure_list(block->procedure_list_head);
  free_statement_list(block->statement_list_head);
  free(block);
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
    print_procedure(curr_proc->procedure, 0);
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
