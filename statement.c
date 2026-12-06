#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "statement.h"

Statement *new_print_var_statement(char *var_name) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_PRINT_VAR;
  statement->u.var_name = var_name;

  return statement;
}

Statement *new_get_input_statement(char *var_name) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_GET_INPUT;
  statement->u.var_name = var_name;

  return statement;
}

Statement *new_print_str_statement(char *str_to_print) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_PRINT_STR;
  statement->u.str_to_print = str_to_print;

  return statement;
}

Statement *new_assign_var_statement(char *var_name, Expression *exp) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_ASSIGN_VAR;
  statement->u.assign_statement.var_name = var_name;
  statement->u.assign_statement.exp = exp;

  return statement;
}

Statement *new_call_proc_statement(char *procedure_name) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_CALL_PROC;
  statement->u.procedure_name = procedure_name;

  return statement;
}
