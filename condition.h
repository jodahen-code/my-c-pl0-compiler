#ifndef CONDITION_H
#define CONDITION_H

#include "expression.h"

typedef enum {
  BOOL_OP_EQUALS,
  BOOL_OP_NOT_EQUALS,
  BOOL_OP_LOWER,
  BOOL_OP_GREATER,
  BOOL_OP_LOWER_EQ,
  BOOL_OP_GREATER_EQ,
  BOOL_OP_ODD
} BoolOp;

typedef struct Condition {
  BoolOp op;
  Expression *left;
  Expression *right;
} Condition;

Condition *new_condition(BoolOp op, Expression *left, Expression *right);
void free_condition(Condition *condition);
void print_condition(Condition *condition, int indent);

#endif
