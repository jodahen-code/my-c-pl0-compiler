#ifndef ASTNODE_H
#define ASTNODE_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// typedef enum { NODE_TRUE, NODE_FALSE, NODE_AND, NODE_OR, NODE_NOT } NodeType;

// TODO: statement struct. There are different kinds of statements. Unionize.

// TODO: expression struct
// TODO: condition struct

typedef struct Block Block;

// Variable owns name. In any constructor it must create a new string for name.
// In each destructor it must be free'd
typedef struct Variable {
  int val;
  bool is_const;
  bool is_initialized;
  char *name;
} Variable;

typedef struct Program {
  Block *main_block;
} Program;

typedef struct Symbol {
  char *name;
} Symbol;

typedef struct VariableList {
  Variable *variable;
  struct VariableList *prev; /* needed for a doubly-linked list only */
  struct VariableList *next; /* needed for singly- or doubly-linked lists */
} VariableList;

typedef struct StringList {
  char *string;
  struct StringList *prev; /* needed for a doubly-linked list only */
  struct StringList *next; /* needed for singly- or doubly-linked lists */
} StringList;

typedef struct Procedure {
  char *name;
  Block *block;
} Procedure;

typedef struct ProcedureList {
  Procedure *procedure;
  struct ProcedureList *prev; /* needed for a doubly-linked list only */
  struct ProcedureList *next; /* needed for singly- or doubly-linked lists */
} ProcedureList;


typedef struct Block {
  // list of Variables
  VariableList *variable_list_head;
  ProcedureList *procedure_list_head;

  // TODO: list of statements
  //
} Block;

Procedure *new_procedure(char *name, Block *block);

Block *new_block(VariableList *var_list_head, ProcedureList *proc_list_head);
VariableList *new_empty_variable_list();
void append_to_list();

// This method takes name as a read only reference.
// It copies the content and allocates it's own string.
// The caller keeps ownership of the parameter name.
Variable *new_default_variable(char *name);
Variable *new_variable(char *name, int val, bool is_const, bool is_initialized);

void make_all_variables_const(VariableList *var_list_head);

void print_program_AST(Program *prgm);
void print_block(Block *block, int indent);
void print_variable_list(VariableList *list_head, int indent);
void print_variable(Variable *var, int indent);

void free_program_AST(Program *prgm);
void free_block(Block *block);

void free_string_list(StringList *list_head);

#endif /* ASTNODE_H */
