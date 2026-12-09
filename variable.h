#ifndef VARIABLE_H
#define VARIABLE_H

#include <stdbool.h>

typedef enum Type { TYPE_UNDEFINED, TYPE_INT } Type;

const char *get_type_name(Type t);

typedef union VarTypeUnion {
  int int_val; // for TYPE_INT
} VarTypeUnion;

// Variable owns name. In any constructor it must create a new string for name.
// In each destructor it must be free'd
typedef struct Variable {
  bool is_const;
  bool is_initialized;
  char *name;

  Type type;
  VarTypeUnion as;
} Variable;

typedef struct VariableList {
  Variable *variable;
  struct VariableList *prev;
  struct VariableList *next;
} VariableList;

Variable *new_default_int_variable(char *name);
Variable *new_variable(char *name, Type type, VarTypeUnion val, bool is_const,
                       bool is_initialized);

  void free_variable(Variable * var);
  void free_variable_list(VariableList * list_head);
  void make_all_variables_in_list_const(VariableList * list_head);

  void print_variable(Variable * var, int indent);
  void print_variable_list(VariableList * list_head, int indent);

#endif
