#ifndef PROCEDURE_H
#define PROCEDURE_H

typedef struct Block Block;

typedef struct Procedure {
  char *name;
  Block *block;
} Procedure;

typedef struct ProcedureList {
  Procedure *procedure;
  struct ProcedureList *prev;
  struct ProcedureList *next;
} ProcedureList;

Procedure *new_procedure(char *name, Block *block);

void free_procedure(Procedure *procedure);
void free_procedure_list(ProcedureList *list_head);
void print_procedure(Procedure *procedure, int indent);
void print_procedure_list(ProcedureList *list_head, int indent);

#endif
