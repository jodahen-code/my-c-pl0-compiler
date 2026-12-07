#ifndef EXPRESSION_H
#define EXPRESSION_H

// forward decl
typedef struct Expression Expression;

typedef enum ExpressionType {
  BINRARY_EXPRESSION,
  UNARY_EXPRESSION,
  VARIABLE_EXPRESSION,
  INT_LITERTAL_EXPRESSION
} ExpressionType;

typedef enum BinaryOp { BIN_OP_MUL, BIN_OP_DIV, BIN_OP_ADD, BIN_OP_SUB } BinaryOp;
typedef enum UnaryOp { U_OP_MINUS, U_OP_PLUS } UnaryOp;

typedef struct Expression {
  ExpressionType type;

  union {
    struct {
      BinaryOp op;
      Expression *left;
      Expression *right;
    } binary;
    Expression *exp; // for unary
    char *var_name; // for variable expression
    int int_val; // for int literal expression
  } u;
} Expression;

// TODO: pseudo constructors for each of the expr types possible.



void free_expression(Expression *exp); // free based on expression type
void print_expression(Expression *exp, int indent); // print based on expression type

#endif
