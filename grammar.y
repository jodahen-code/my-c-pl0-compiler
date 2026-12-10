
%code requires {
#include "program.h"
#include "procedure.h"
#include "stringlist.h"
#include "variable.h"
#include "block.h"
#include "expression.h"
#include "condition.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "utlist.h"
#include "program.h"
#include "code_gen.h"
#include "semantic_static_analysis.h"


void yyerror(const char *s);
int yylex(void);
struct yy_buffer_state *yy_scan_string(char *str);
void yy_delete_buffer(struct yy_buffer_state *buffer);

/* Ergebnis pro Parse-Durchgang */
Program *program;
%}

// %parse-param (ASTNode * root), if you want to give the head of the ast to yyparse as a param instead of a c global


// union lands inside the tab.h file as the yylval union.
// it gets the members literally as they are here.
// then in flex you can assign to a member in yylval corresponding to the
// token that you are handling. For example take an IDENT.
// We need Information on it. So we give the union yylval a struct, which will
// hold all the information of an IDENT. This struct can be filled in the lexer
// which knows the name and line number for example. And here in the bison, via
// the dollar notation, you directly get the tokens yylval object.
%union {
  int int_val;
  char *string_val;
  Block *block;
  Program *program;
  Variable *variable;
  VariableList *variable_list;
  StringList *string_list;
  ProcedureList *procedure_list;
  Procedure *procedure;
  StatementListNode *statement_list_node;
  Expression *expression;
  Condition *condition;
}

%type <program> program
%type <block> block
%type <variable> initialization
%type <variable_list> initialization_list const_initializations variable_declaration variable_declaration_list opt_variable_declarations var_declarations
%type <string_list> IDENT_list
%type <procedure_list> PROCEDURE_definition_list PROCEDURE_list
%type <procedure>  PROCEDURE_definition
%type <statement_list_node>  statement_list statement
%type <expression>  expression
%type <condition> condition
%token <string_val> IDENT STRING_LITERAL
%token <int_val> NUMBER


%token EOL CONST BLOCK_BEGIN BLOCK_END CALL VAR PROCEDURE IF THEN DO WHILE ODD REPEAT UNTIL

%left '+' '-'
%left '*' '/'
%precedence UMINUS UPLUS // the one declared later has higher precedence. We use it for unary '-' and '+'
%left '(' ')'

%%

program :
        block '.'
        {
          program = malloc(sizeof(Program));
          program->main_block = $1;
        }
        ;

block:
     opt_variable_declarations PROCEDURE_list statement
     {
        /* block declarations and Procedure list can be empty
          *
          * create a new Block with the
          *   variable list returned from $1
          *   the Procedure_list from $2
          *   and the statement lits from $3
          *
          * return the block, gives ownership to caller
          * */
          $$ = new_block($1, $2, $3);
      }
     ;

opt_variable_declarations:
                     variable_declaration_list
                     {
                     /* can't build a list here because %empty would lead to ambiguity
                      * i.e. can't do variable_declarations:  variable_declarations variable_declaration | %empty
                      * returns the variable list from $1
                      * */
                      $$ = $1;
                     }
                  | %empty
                    { $$ = NULL; }
                  ;

variable_declaration_list:
                variable_declaration
                  { $$ = $1; }
                | variable_declaration_list variable_declaration
                {
                  /*merges the variable list from $2 into the one at $1 and returns it*/
                  DL_CONCAT($1, $2);
                  $$ = $1;
                }
                ;

variable_declaration:
           const_initializations
           {
             /*returns a Variable list, where all the variables inside are const
              * just forward
              * */
              $$ = $1;
           }
           | var_declarations
           {
              /*returns a Variable list where the variables are not const */
              $$ = $1;
           }
           ;

const_initializations:
                     CONST initialization_list ';'
                     {
                        /* returns a Variable list from $2. the variables were created and given a value.
                          * we will run through the list and set every varibale to be const
                          * */
                        make_all_variables_in_list_const($2);
                        $$ = $2;
                     }
         ;

initialization_list:
                   initialization_list ',' initialization
                   {
                    /* appends initialization to initialization_list
                      * and then it returns the list as its value
                      * */

                    VariableList *item = malloc(sizeof(VariableList));
                    if (item == NULL) {
                      perror("malloc");
                      exit(-1);
                    }
                    item->variable = $3;

                    DL_APPEND($1, item);
                    $$ = $1;
                   }
                   | initialization
                   {
                    /*
                     * return a new VariableList with the Variable of $1
                     * as its only entry
                    * */

                    VariableList *item, *head = NULL;
                    item = malloc(sizeof(VariableList));
                    if (item == NULL) {
                      perror("malloc");
                      exit(-1);
                    }
                    item->variable = $1;

                    DL_APPEND(head, item);
                    $$ = head;
                   }
                  ;

initialization:
              IDENT '=' NUMBER
              {
                  /* returns a newly created Variable* with a value
                   * we only support int initializations here
                  * */

                VarTypeUnion val;
                val.int_val = $3;
                $$ = new_variable($1, TYPE_INT, val, false, true);
                free($1); // free string_val of yylval
              }
              ;

var_declarations:
                VAR IDENT_list ';'
                {
                /* 1. Takes a list of names of $2
                 * 2. makes a new Variable for each with no value or a default. lets see.
                 * 3. builds up the new Variable list
                 * 4. NEEDS TO FREE THE IDENT_list HERE!!!!!!!!!!!!!!! IDENT_list gets consumed here.
                 * */

                  StringList *names_head = $2;

                  VariableList *item, *var_head = NULL;

                  StringList *curr_name;
                  DL_FOREACH(names_head, curr_name) {

                    // TODO: error handling
                    Variable * var = new_default_int_variable(curr_name->string);

                    item = malloc(sizeof(VariableList));
                    if (item == NULL) {
                    perror("malloc");
                      exit(-1);
                    }

                    item->variable = var;
                    DL_APPEND(var_head, item);
                  }


                  free_string_list(names_head);

                  $$ = var_head;
                }
                ;

IDENT_list:
          IDENT
          {
            /*inits a new String list with the name of IDENT and returns it*/


            StringList *item, *head = NULL;
            item = malloc(sizeof(StringList));
            if (item == NULL) {
              perror("malloc");
              exit(-1);
            }

            item->string = $1;

            DL_APPEND(head, item);
            $$ = head;

            // IMPORTANT: it must be freed by the caller. Not Part of the AST.

          }
          | IDENT_list ',' IDENT
          {
          /* Appends the IDENT string to the IDENT_list and returns the list*/

              StringList *item = malloc(sizeof(StringList));
              if (item == NULL) {
                  perror("malloc");
                  exit(-1);
              }
              item->string = $3;

              DL_APPEND($1, item);
              $$ = $1;

              // IMPORTANT: it must be freed by the caller. Not Part of the AST.
          }
          ;


/*
 * Can't grow the list here because %empty would lead to ambiguity.
 *
 * Meaning we have to separate list growing from %empty.
 *
 * list: item
 *    | list item
 *    | %empty
 *    ;
 *
 * The idea is that list can be empty or can grow to be a list of items.
 * But then there are to ways to get one item. First rule and second + third rule.
 * That is ambiguous. So we grow the list in PROCEDURE_definition_list.
 *
 * */
PROCEDURE_list:
              PROCEDURE_definition_list
              {
                $$ = $1;
              }
              | %empty { $$ = NULL; }
              ;

PROCEDURE_definition_list:
                         PROCEDURE_definition
                         {
                          /*
                           * return a Procedure list with $1 as its only item
                           * */
                            Procedure *procedure = $1;

                            ProcedureList *item, *head = NULL;
                            item = malloc(sizeof(ProcedureList));
                            if (item == NULL) {
                              perror("malloc");
                              exit(-1);
                            }
                            item->procedure = procedure;



                            DL_APPEND(head, item);

                            $$ = head;
                         }
                         | PROCEDURE_definition_list PROCEDURE_definition
                         {
                            /* appends the proceture from $2  to the Procedurelist from $1
                              * and then it returns the list as its value
                              * */

                            Procedure *new_procedure = $2;
                            ProcedureList *list_head = $1;

                            ProcedureList *item = malloc(sizeof(ProcedureList));
                            if (item == NULL) {
                              perror("malloc");
                              exit(-1);
                            }
                            item->procedure = new_procedure;

                            DL_APPEND(list_head, item);
                            $$ = list_head;
                         }
                         ;

PROCEDURE_definition:
                    PROCEDURE IDENT ';' block ';' { $$ = new_procedure($2, $4); }
                    ;
/*
 * According to EBNF of Pl0 on wikipedia this can be empty.
 *
 * We return a StatementList with each rule here. That way we serve %empty by
 * returning an empty List (in utlist thats just NULL). And we serve the begin
 * and end statement list.
 * */
statement:
         %empty
         {
            $$ = NULL;
         }
         | BLOCK_BEGIN statement_list BLOCK_END { $$ = $2; }
         | '!' expression
         {
              Statement *st = new_print_expression_val($2);
              StatementListNode* list_head = NULL;
              DL_APPEND(list_head, new_statement_list_item(st));
              $$ = list_head;

         }
         | '!' STRING_LITERAL
         {
              Statement *st = new_print_str_statement($2);
              free($2);
              StatementListNode* list_head = NULL;
              DL_APPEND(list_head, new_statement_list_item(st));
              $$ = list_head;
         }
         | '?' IDENT
         {
              Statement *st = new_get_input_statement($2);
              free($2);
              StatementListNode* list_head = NULL;
              DL_APPEND(list_head, new_statement_list_item(st));
              $$ = list_head;
         }
         | IDENT ':' '=' expression
         {
              Statement *st = new_assign_var_statement($1, $4);
              free($1);
              StatementListNode* list_head = NULL;
              DL_APPEND(list_head, new_statement_list_item(st));
              $$ = list_head;
         }
         | CALL IDENT
         {
              Statement *st = new_call_proc_statement($2);
              free($2);
              StatementListNode* list_head = NULL;
              DL_APPEND(list_head, new_statement_list_item(st));
              $$ = list_head;
         }
         | IF condition THEN statement
         {
          Statement *st = new_if_statement($2, $4);
          StatementListNode* list_head = NULL;
          DL_APPEND(list_head, new_statement_list_item(st));
          $$ = list_head;
         }
         | WHILE condition DO statement
         {
          Statement *st = new_while_statement($2, $4);
          StatementListNode* list_head = NULL;
          DL_APPEND(list_head, new_statement_list_item(st));
          $$ = list_head;
         }
         | REPEAT statement UNTIL condition
         {
          Statement *st = new_repeat_until_statement($4, $2);
          StatementListNode* list_head = NULL;
          DL_APPEND(list_head, new_statement_list_item(st));
          $$ = list_head;
         }
         ;


statement_list:
              statement { $$ = $1; }
              | statement_list ';' statement
              {
                DL_CONCAT($1, $3);
                $$ = $1;
              }
              ;

expression:
          expression '*' expression {$$=new_binary_expression(BIN_OP_MUL, $1, $3);}
          | expression '/' expression {$$=new_binary_expression(BIN_OP_DIV, $1, $3);}
          | expression '+' expression {$$=new_binary_expression(BIN_OP_ADD, $1, $3);}
          | expression '-' expression {$$=new_binary_expression(BIN_OP_SUB, $1, $3);}
          | '-' expression %prec UMINUS
          { /*context dependent higher precedence*/
            $$ = new_unary_expression(U_OP_MINUS, $2);
          }
          | '+' expression %prec UPLUS  { /*context dependent higher precedence*/
                printf("I AM UNARY +\n");
                $$ = new_unary_expression(U_OP_PLUS, $2);
            }
          | IDENT {$$=new_variable_expression($1); free($1);}
          | NUMBER {$$=new_int_literal_expression($1);}
          | '(' expression ')' {$$=$2;}
          ;

condition: ODD expression
          { $$ = new_condition(BOOL_OP_ODD, NULL, $2); }
         | expression '=' expression
          { $$ = new_condition(BOOL_OP_EQUALS, $1, $3); }
         | expression '#' expression
          { $$ = new_condition(BOOL_OP_NOT_EQUALS, $1, $3); }
         | expression '<' expression
          { $$ = new_condition(BOOL_OP_LOWER, $1, $3); }
         | expression '>' expression
          { $$ = new_condition(BOOL_OP_GREATER, $1, $3); }
         | expression '<' '=' expression
          { $$ = new_condition(BOOL_OP_LOWER_EQ, $1, $4); }
         | expression '>' '=' expression
          { $$ = new_condition(BOOL_OP_GREATER_EQ, $1, $4); }
         ;

%%

int main() {
  printf("Pl0 Interpreter.");

  char buffer[1024];
  while (1) {
    printf("> ");
    if (!fgets(buffer, sizeof(buffer), stdin))
      break;
    if (buffer[0] == '\n') {
      printf("Ende.\n");
      break;
    }

    /* Jede Zeile aus String parsen */
    struct yy_buffer_state *b = yy_scan_string(buffer);
    if (yyparse() == 0) {
      // print_program(program);

      SymbolTable* table = semantic_static_analysis(program);

      // next steps with symbol table...
      print_symbol_table(table, 0);

      generate_code(program, table);
      free_program(program);
      free_symbol_table(table);
    }
    yy_delete_buffer(b);
  }

  return 0;
}
