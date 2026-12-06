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
  Statement *procedure;
  struct StatementList *prev; /* needed for a doubly-linked list only */
  struct StatementList *next; /* needed for singly- or doubly-linked lists */
} StatementList;



#endif // STATEMENT_H
