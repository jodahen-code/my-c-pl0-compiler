#include <stdlib.h>

#include "expression.h"
#include "utils.h"


/* Forward declarations - implementations will be completed when expression types are defined */

void free_expression(Expression *exp) {
  if (exp == NULL) {
    return;
  }
  /* TODO: free expression-specific data when expression types are defined */


	// fe binary expr need to free left right
	// unary need to free exp
	// variable exprs need to free var_name
	




  free(exp);
}

void print_expression(Expression *exp, int indent) {
  if (exp == NULL) {
    return;
  }
  print_indent(indent);


	// print type of expr at indent
	//
	//
	// then details with more indent


	// like binary expr: print op and left right
	// unary print u op type and exp
	// variable print variable expr type and varname
	// int literal print int literal : value



  printf("placeholder\n");
}
