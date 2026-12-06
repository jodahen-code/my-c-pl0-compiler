#ifndef STATEMENT_H
#define STATEMENT_H

#include "astnode.h"
#include "expression.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum {
  STATEMENT_PRINT_VAR,
  STATEMENT_GET_INPUT,
  STATEMENT_PRINT_STR,
  STATEMENT_ASSIGN_VAR,
  STATEMENT_CALL_PROC,
  STATEMENT_IF,
  STATEMENT_WHILE
} StatementType;

typedef struct Statement {
  StatementType type;

  union {
    char *var_name; // for print var or input into var.
    char *str_to_print; 
    struct {
      char *var_name;
      Expression *exp; 
    } assign_statement;
    char *procedure_name; // for call procedure statement 
	
// TODO: if and while statements
  } u;
} Statement;

typedef struct StatementList {
  Statement *statement;
  struct StatementList *prev; /* needed for a doubly-linked list only */
  struct StatementList *next; /* needed for singly- or doubly-linked lists */
} StatementList;

Statement *new_print_var_statement(char *var_name);
Statement *new_get_input_statement(char *var_name);
Statement *new_print_str_statement(char *str_to_print);
Statement *new_assign_var_statement(char *var_name, Expression *exp);
Statement *new_call_proc_statement(char *procedure_name);

void free_statement(Statement *statement);
void print_statement(Statement *statement, int indent);

#endif // STATEMENT_H
