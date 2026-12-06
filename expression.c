#include "expression.h"
#include "statement.h"

/* Forward declarations - implementations will be completed when expression types are defined */

void free_expression(Expression *exp) {
  if (exp == NULL) {
    return;
  }
  /* TODO: free expression-specific data when expression types are defined */
  free(exp);
}

void print_expression(Expression *exp, int indent) {
  if (exp == NULL) {
    return;
  }
  for (int i = 0; i < indent; i++) {
    printf("  ");
  }
  printf("placeholder\n");
}
