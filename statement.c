#include "statement.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "condition.h"
#include "expression.h"
#include "utils.h"
#include "utlist.h"

Statement *new_print_expression_val(Expression *expression) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_PRINT_EXPRESSION_VAL;
  statement->u.exp = expression;

  return statement;
}

Statement *new_get_input_statement(char *var_name) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_GET_INPUT;
  statement->u.var_name = strdup(var_name);
  if (statement->u.var_name == NULL) {
    perror("strdup");
    free(statement);
    return NULL;
  }

  return statement;
}

Statement *new_print_str_statement(char *str_to_print) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_PRINT_STR;
  statement->u.str_to_print = strdup(str_to_print);
  if (statement->u.str_to_print == NULL) {
    perror("strdup");
    free(statement);
    return NULL;
  }

  return statement;
}

Statement *new_assign_var_statement(char *var_name, Expression *exp) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_ASSIGN_VAR;
  statement->u.assign_statement.var_name = strdup(var_name);
  if (statement->u.assign_statement.var_name == NULL) {
    perror("strdup");
    free(statement);
    return NULL;
  }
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
  statement->u.procedure_name = strdup(procedure_name);
  if (statement->u.procedure_name == NULL) {
    perror("strdup");
    free(statement);
    return NULL;
  }

  return statement;
}

Statement *new_if_statement(Condition *condition,
                            StatementListNode *statement_list) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_IF;
  statement->u.control_flow.condition = condition;
  statement->u.control_flow.statement_list = statement_list;

  return statement;
}

Statement *new_while_statement(Condition *condition,
                               StatementListNode *statement_list) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_WHILE;
  statement->u.control_flow.condition = condition;
  statement->u.control_flow.statement_list = statement_list;

  return statement;
}

Statement *new_repeat_until_statement(Condition *condition,
                                      StatementListNode *statement_list) {
  Statement *statement = malloc(sizeof(Statement));
  if (statement == NULL) {
    perror("malloc");
    return NULL;
  }

  statement->type = STATEMENT_REPEAT_UNTIL;
  statement->u.control_flow.condition = condition;
  statement->u.control_flow.statement_list = statement_list;

  return statement;
}

void free_statement(Statement *statement) {
  if (statement == NULL) {
    return;
  }

  switch (statement->type) {
  case STATEMENT_PRINT_EXPRESSION_VAL:
    free_expression(statement->u.exp);
    break;
  case STATEMENT_GET_INPUT:
    free(statement->u.var_name);
    break;
  case STATEMENT_PRINT_STR:
    free(statement->u.str_to_print);
    break;
  case STATEMENT_ASSIGN_VAR:
    free(statement->u.assign_statement.var_name);
    free_expression(statement->u.assign_statement.exp);
    break;
  case STATEMENT_CALL_PROC:
    free(statement->u.procedure_name);
    break;
  case STATEMENT_IF:
  case STATEMENT_REPEAT_UNTIL:
  case STATEMENT_WHILE:
    free_condition(statement->u.control_flow.condition);
    free_statement_list(statement->u.control_flow.statement_list);
    break;
  }

  free(statement);
}

void print_statement(Statement *statement, int indent) {
  if (statement == NULL) {
    return;
  }

  print_indent(indent);

  // Print statement type
  switch (statement->type) {
  case STATEMENT_PRINT_EXPRESSION_VAL:
    printf("print expression value:\n");
    break;
  case STATEMENT_GET_INPUT:
    printf("get input statement:\n");
    break;
  case STATEMENT_PRINT_STR:
    printf("print string statement:\n");
    break;
  case STATEMENT_ASSIGN_VAR:
    printf("assign statement:\n");
    break;
  case STATEMENT_CALL_PROC:
    printf("call procedure statement:\n");
    break;
  case STATEMENT_IF:
    printf("if statement:\n");
    break;
  case STATEMENT_WHILE:
    printf("while statement:\n");
    break;
  case STATEMENT_REPEAT_UNTIL:
    printf("repeat until statement:\n");
    break;
  }

  // Print type-specific info with one more indent
  int next_indent = indent + 1;

  switch (statement->type) {
  case STATEMENT_PRINT_EXPRESSION_VAL:
    print_expression(statement->u.exp, indent + 1);
    break;
  case STATEMENT_GET_INPUT:
    print_indent(next_indent);
    printf("var: \"%s\"\n", statement->u.var_name);
    break;
  case STATEMENT_PRINT_STR:
    print_indent(next_indent);
    printf("string to print: \"%s\"\n", statement->u.str_to_print);
    break;
  case STATEMENT_ASSIGN_VAR:
    print_indent(next_indent);
    printf("var: \"%s\"\n", statement->u.assign_statement.var_name);
    print_expression(statement->u.assign_statement.exp, next_indent);
    break;
  case STATEMENT_CALL_PROC:
    print_indent(next_indent);
    printf("procedure name: \"%s\"\n", statement->u.procedure_name);
    break;
  case STATEMENT_IF:
  case STATEMENT_REPEAT_UNTIL:
  case STATEMENT_WHILE:
    print_indent(next_indent);
    printf("condition:\n");
    print_condition(statement->u.control_flow.condition, next_indent + 1);
    print_indent(next_indent);
    printf("body:\n");
    print_statement_list(statement->u.control_flow.statement_list,
                         next_indent + 1);
    break;
  }
}

void free_statement_list(StatementListNode *list_head) {
  StatementListNode *curr, *tmp;
  DL_FOREACH_SAFE(list_head, curr, tmp) {
    DL_DELETE(list_head, curr);
    free_statement(curr->statement);
    free(curr);
  }
}

StatementListNode *new_statement_list_item(Statement *statement) {
  StatementListNode *item = malloc(sizeof(StatementListNode));
  item->statement = statement;
  return item;
}

void print_statement_list(StatementListNode *list_head, int indent) {
  // print statement list
  if (list_head == NULL) {
    print_indent(indent);
    printf("no statements\n");
  } else {
    StatementListNode *curr_st;
    DL_FOREACH(list_head, curr_st) {
      print_statement(curr_st->statement, indent);
    }
  }
}
