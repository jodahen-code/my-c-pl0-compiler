#ifndef VARIABLE_H
#define VARIABLE_H

#include <stdbool.h>

// Variable owns name. In any constructor it must create a new string for name.
// In each destructor it must be free'd
typedef struct Variable {
  int val;
  bool is_const;
  bool is_initialized;
  char *name;
} Variable;

typedef struct VariableList {
  Variable *variable;
  struct VariableList *prev;
  struct VariableList *next;
} VariableList;

Variable *new_default_variable(char *name);
Variable *new_variable(char *name, int val, bool is_const, bool is_initialized);

void free_variable(Variable *var);
void free_variable_list(VariableList *list_head);
void make_all_variables_in_list_const(VariableList *list_head);

void print_variable(Variable *var, int indent);
void print_variable_list(VariableList *list_head, int indent);

#endif
