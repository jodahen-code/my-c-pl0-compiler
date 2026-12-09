#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utlist.h"
#include "variable.h"

const char *get_type_name(Type t) {
  switch (t) {
  case TYPE_INT:
    return "int";
  case TYPE_UNDEFINED:
    return "undefined";
  }
}

Variable *new_default_int_variable(char *name) {
  VarTypeUnion val = {0};
  val.int_val = 0;
  return new_variable(name, TYPE_INT, val, false, false);
}

Variable *new_variable(char *name, Type type, VarTypeUnion val, bool is_const,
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
  var->type = type;
  var->as = val;

  return var;
}

void free_variable(Variable *var) {
  free(var->name);
  free(var);
}

void free_variable_list(VariableList *list_head) {
  VariableList *curr, *tmp;
  DL_FOREACH_SAFE(list_head, curr, tmp) {
    DL_DELETE(list_head, curr);
    free_variable(curr->variable);
    free(curr);
  }
}

void make_all_variables_in_list_const(VariableList *list_head) {
  VariableList *curr;
  DL_FOREACH(list_head, curr) { curr->variable->is_const = true; }
}

void print_variable(Variable *var, int indent) {
  if (var == NULL) {
    return;
  }

  for (int i = 0; i < indent; i++)
    printf("  ");

  switch (var->type) {

  case TYPE_INT: {
    printf("%-15s = type: %10s %-10d %6s %10s\n", var->name,
           get_type_name(var->type), var->as.int_val,
           var->is_const ? "const" : "",
           var->is_initialized ? "initialized" : "uninitialized");
    break;
  }
  default:
    break;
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
