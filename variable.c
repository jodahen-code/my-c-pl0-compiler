#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utlist.h"
#include "variable.h"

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
  DL_FOREACH(list_head, curr) {
    curr->variable->is_const = true;
  }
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
