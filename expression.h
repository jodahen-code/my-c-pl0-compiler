#ifndef EXPRESSION_H
#define EXPRESSION_H

typedef struct Expression Expression;

void free_expression(Expression *exp);
void print_expression(Expression *exp, int indent);

#endif
