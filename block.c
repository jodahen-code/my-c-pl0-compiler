#include <stdio.h>
#include <stdlib.h>

#include "block.h"
#include "procedure.h"
#include "utils.h"
#include "utlist.h"

Block *new_block(VariableList *var_list_head, ProcedureListNode *proc_list_head,
                 StatementListNode *st_list_head) {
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

  ProcedureListNode *curr_proc;
  DL_FOREACH(block->procedure_list_head, curr_proc) {
    print_indent(indent + 1);
    print_procedure(curr_proc->procedure, 0);
  }

  print_statement_list(block->statement_list_head, indent + 1);
}
