%{
#include <stdlib.h>
#include "grammar.tab.h"
void yyerror(char *);
%}


%option yylineno

%%
[y=;,\.\?!\*\-\+/:<>#\(\)] { /*printf("Just gonna give it to ya: %c %d \n", *yytext, *yytext);*/ return *yytext; }
"const"     { return CONST; }
"var"     { return VAR; }
"begin"     { return BLOCK_BEGIN; }
"end"     { return BLOCK_END; }
"call"     { return CALL; }
"procedure" { return PROCEDURE;}
"if" { return IF;}
"then" { return THEN;}
"while" { return WHILE;}
"do" { return DO;}
"odd" { return ODD;}
"repeat" { return REPEAT; }
"until" { return UNTIL; }
[a-zA-Z][a-zA-Z0-9_]* {
  yylval.string_val = strndup(yytext, yyleng); // duplicate string into yylval NEEDS TO BE FREED
  return IDENT;
  }
[0-9]+ {
  yylval.int_val = atoi(yytext);
  return NUMBER;
  }

\"[^"]*\" {
  yylval.string_val = strndup(yytext+1, yyleng-2); // duplicate string into yylval NEEDS TO BE FREED. Removes the quotes
  return STRING_LITERAL;
  }

[ \r\t\n]+ ; /* skip whitespace */
%%


int yywrap(void) { return 1; }
void yyerror(char *s) {fprintf(stderr, "%s\n", s);}

