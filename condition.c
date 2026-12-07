#include <stdio.h>
#include <stdlib.h>

#include "condition.h"
#include "utils.h"
#include "utlist.h"

Condition *new_condition(BoolOp op, Expression *left, Expression *right) {
  Condition *condition = malloc(sizeof(Condition));
  if (!condition)
    return NULL;

  condition->op = op;
  condition->left = left;
  condition->right = right;

  return condition;
}

void free_condition(Condition *condition) {
  if (!condition)
    return;

  free_expression(condition->left);
  free_expression(condition->right);
  free(condition);
}

void print_condition(Condition *condition, int indent) {
  if (!condition) {
    printf("%*sNULL\n", indent, "");
    return;
  }

  print_indent(indent);

  switch (condition->op) {
  case BOOL_OP_EQUALS:
    printf("Condition (equals):\n");
    break;
  case BOOL_OP_NOT_EQUALS:
    printf("Condition (not equals):\n");
    break;
  case BOOL_OP_LOWER:
    printf("Condition (lower):\n");
    break;
  case BOOL_OP_GREATER:
    printf("Condition (greater):\n");
    break;
  case BOOL_OP_LOWER_EQ:
    printf("Condition (lower or equal):\n");
    break;
  case BOOL_OP_GREATER_EQ:
    printf("Condition (greater or equal):\n");
    break;
  case BOOL_OP_ODD:
    printf("Condition (odd):\n");
    break;
  }

  int next_indent = indent + 1;

  if (condition->left == NULL && condition->right == NULL) {
    print_indent(next_indent);
    printf("Left  and right expression is null\n");
    return;
  }

  if (condition->left) {

    print_indent(next_indent);
    printf("left:\n");
    print_expression(condition->left, next_indent + 1);
  }

  if (condition->right) {
    print_indent(next_indent);
    printf("right:\n");
    print_expression(condition->right, next_indent + 1);
  }
}
