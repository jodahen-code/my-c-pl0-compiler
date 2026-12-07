#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utlist.h"
#include "procedure.h"
#include "block.h"

Procedure *new_procedure(char *name, Block *block) {
  Procedure *procedure = malloc(sizeof(Procedure));
  procedure->block = block;
  procedure->name = name;

  return procedure;
}

void free_procedure(Procedure *procedure) {
  free(procedure->name);
  // free_block(procedure->block); - block is freed via procedure_list iteration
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

void print_procedure(Procedure *procedure, int indent) {
  if (procedure == NULL) {
    return;
  }

  for (int i = 0; i < indent; i++)
    printf("  ");

  printf("procedure %s\n", procedure->name);
  print_block(procedure->block, indent + 1);
}

void print_procedure_list(ProcedureList *list_head, int indent) {
  ProcedureList *curr;
  DL_FOREACH(list_head, curr) {
    print_procedure(curr->procedure, indent);
  }
}
