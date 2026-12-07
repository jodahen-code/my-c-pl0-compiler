#include <stdlib.h>
#include <string.h>

#include "expression.h"
#include "utils.h"

/* Pseudo constructors */

Expression *new_binary_expression(BinaryOp op, Expression *left,
                                  Expression *right) {
  Expression *exp = malloc(sizeof(Expression));
  if (!exp)
    return NULL;

  exp->type = BINARY_EXPRESSION;
  exp->u.binary.op = op;
  exp->u.binary.left = left;
  exp->u.binary.right = right;

  return exp;
}

Expression *new_unary_expression(UnaryOp op, Expression *exp) {
  Expression *result = malloc(sizeof(Expression));
  if (!result)
    return NULL;

  result->type = UNARY_EXPRESSION;
  result->u.unary.op = op;
  result->u.unary.exp = exp;

  return result;
}

Expression *new_variable_expression(const char *var_name) {
  Expression *exp = malloc(sizeof(Expression));
  if (!exp)
    return NULL;

  exp->type = VARIABLE_EXPRESSION;
  exp->u.var_name = strdup(var_name);

  return exp;
}

Expression *new_int_literal_expression(int val) {
  Expression *exp = malloc(sizeof(Expression));
  if (!exp)
    return NULL;

  exp->type = INT_LITERTAL_EXPRESSION;
  exp->u.int_val = val;

  return exp;
}

void free_expression(Expression *exp) {
  if (exp == NULL)
    return;

  switch (exp->type) {
  case BINARY_EXPRESSION:
    free_expression(exp->u.binary.left);
    free_expression(exp->u.binary.right);
    break;
  case UNARY_EXPRESSION:
    free_expression(exp->u.unary.exp);
    break;
  case VARIABLE_EXPRESSION:
    free(exp->u.var_name);
    break;
  case INT_LITERTAL_EXPRESSION:
    break;
  }
  free(exp);
}

void print_expression(Expression *exp, int indent) {
  print_indent(indent);

  switch (exp->type) {
  case BINARY_EXPRESSION:
    printf("BinaryExpression(\n");
    print_indent(indent + 2);
    printf("op: ");
    switch (exp->u.binary.op) {
    case BIN_OP_MUL:
      printf("*\n");
      break;
    case BIN_OP_DIV:
      printf("/\n");
      break;
    case BIN_OP_ADD:
      printf("+\n");
      break;
    case BIN_OP_SUB:
      printf("-\n");
      break;
    }
    print_indent(indent + 2);
    printf("left:\n");
    print_expression(exp->u.binary.left, indent + 4);
    print_indent(indent + 2);
    printf("right:\n");
    print_expression(exp->u.binary.right, indent + 4);
    print_indent(indent);
    printf(")\n");
    break;
  case UNARY_EXPRESSION:
    printf("UnaryExpression(\n");
    print_indent(indent + 2);
    printf("op: ");
    switch (exp->u.unary.op) {
    case U_OP_MINUS:
      printf("-\n");
      break;
    case U_OP_PLUS:
      printf("+\n");
      break;
    }
    print_indent(indent + 2);
    printf("inner:\n");
    print_expression(exp->u.unary.exp, indent + 4);
    print_indent(indent);
    printf(")\n");
    break;
  case VARIABLE_EXPRESSION:
    printf("VariableExpression(%s)\n", exp->u.var_name);
    break;
  case INT_LITERTAL_EXPRESSION:
    printf("IntLiteralExpression(%d)\n", exp->u.int_val);
    break;
  }
}
