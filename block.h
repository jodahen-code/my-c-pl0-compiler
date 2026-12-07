#ifndef BLOCK_H
#define BLOCK_H

#include "variable.h"
#include "statement.h"

// forward declarations
typedef struct ProcedureList ProcedureList;



typedef struct Block {
  VariableList *variable_list_head;
  ProcedureList *procedure_list_head;
  StatementList *statement_list_head;
} Block;

Block *new_block(VariableList *var_list_head, ProcedureList *proc_list_head, StatementList *st_list_head);

void free_block(Block *block);
void print_block(Block *block, int indent);

#endif
