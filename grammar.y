%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "utlist.h"
#include "astnode.h"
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
}

%type <program> program
%type <block> block
%type <variable> initialization
%type <variable_list> initialization_list const_initializations variable_declaration variable_declaration_list opt_variable_declarations var_declarations
%type <string_list> IDENT_list
%type <procedure_list> PROCEDURE_definition_list PROCEDURE_list
%type <procedure>  PROCEDURE_definition
%token <string_val> IDENT
%token <int_val> NUMBER


%token EOL CONST BLOCK_BEGIN BLOCK_END CALL VAR PROCEDURE IF THEN DO WHILE ODD STRING_LITERAL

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
          $$ = new_block($1, $2);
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
                        make_all_variables_const($2);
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
                  * */
                $$ = new_variable($1, $3, false, true);
                free($1); // free string_val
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
                    Variable * var = new_default_variable(curr_name->string);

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

            // it must be freed by the caller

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
          }
          ;



PROCEDURE_list:
              PROCEDURE_definition_list 
              { 
                /* can't grow the list here because %empty would lead to ambiguity*/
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

statement: %empty { /*According to EBNF of Pl0 on wikipedia this can be empty. Lets return a list of statements here always. Return empty list*/ }
         | BLOCK_BEGIN statement_list BLOCK_END // all lists with only one statement or NULL. But statement list can return a greater list of statements
         | '!' expression
         | '!' STRING_LITERAL
         | '?' IDENT
         | IDENT ':' '=' expression
         | CALL IDENT
         | IF condition THEN statement
         | WHILE condition DO statement
         ;

statement_list: statement
          | statement_list ';' statement
          ;

expression: expression '*' expression {printf("times\n");} // return the type of expreession needed
          | expression '/' expression {printf("durch\n");}
          | expression '+' expression {printf("add\n");}
          | expression '-' expression {printf("sub\n");}
          | '-' expression %prec UMINUS { /*context dependent higher precedence*/
              printf("I AM UNARY -\n");
            }
          | '+' expression %prec UPLUS  { /*context dependent higher precedence*/ 
                printf("I AM UNARY +\n");
            }
          | IDENT
          | NUMBER
          | '(' expression ')'
          ;

condition: ODD expression
         | expression '=' expression // return the type of condition needed
         | expression '#' expression
         | expression '<' expression
         | expression '>' expression
         | expression '<' '=' expression
         | expression '>' '=' expression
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
      print_program_AST(program);
      // generateCode(root);
      free_program_AST(program);
    }
    yy_delete_buffer(b);
  }

  return 0;
}
