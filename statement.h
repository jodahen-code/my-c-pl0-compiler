#ifndef STATEMENT_H
#define STATEMENT_H

#include "condition.h"
#include "expression.h"
#include <stdbool.h>

// forward decl
typedef struct StatementList StatementListNode;

typedef enum {
  STATEMENT_PRINT_EXPRESSION_VAL,
  STATEMENT_GET_INPUT,
  STATEMENT_PRINT_STR,
  STATEMENT_ASSIGN_VAR,
  STATEMENT_CALL_PROC,
  STATEMENT_IF,
  STATEMENT_WHILE,
  STATEMENT_REPEAT_UNTIL,
} StatementType;

typedef struct Statement {
  StatementType type;

  union {
    Expression *exp; // for print expression value
    char *var_name;  // for input into var.
    char *str_to_print;
    struct {
      char *var_name;
      Expression *exp;
    } assign_statement;
    char *procedure_name; // for call procedure statement
    struct {
      Condition *condition;
      StatementListNode *statement_list;
    } control_flow; // for if and while
  } u;
} Statement;

typedef struct StatementList {
  Statement *statement;
  struct StatementList *prev; /* needed for a doubly-linked list only */
  struct StatementList *next; /* needed for singly- or doubly-linked lists */
} StatementListNode;

StatementListNode *new_statement_list_item(Statement *statement);

Statement *new_print_expression_val(Expression *exp);
Statement *new_get_input_statement(char *var_name);
Statement *new_print_str_statement(char *str_to_print);
Statement *new_assign_var_statement(char *var_name, Expression *exp);
Statement *new_call_proc_statement(char *procedure_name);
Statement *new_if_statement(Condition *condition,
                            StatementListNode *statement_list);
Statement *new_while_statement(Condition *condition,
                               StatementListNode *statement_list);
Statement *new_repeat_until_statement(Condition *condition,
                                      StatementListNode *statement_list);

void free_statement_list(StatementListNode *list_head);
void free_statement(Statement *statement);
void print_statement(Statement *statement, int indent);
void print_statement_list(StatementListNode *list_head, int indent);

#endif // STATEMENT_H
