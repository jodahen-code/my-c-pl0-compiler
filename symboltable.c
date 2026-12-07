#include "symboltable.h"
#include "block.h"
#include "procedure.h"
#include "uthash.h"
#include "utlist.h"
#include "variable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SymbolTable *new_symbol_table_from_block(Block *block);
void exit_with_error_if_ident_already_defined(SymbolTable *table,
                                              Identifier ident);

SymbolTable *new_symbol_table_from_program_ast(Program *program) {
  return new_symbol_table_from_block(program->main_block);
}

SymbolTable *new_symbol_table_from_block(Block *block) {
  SymbolTable *local_table = malloc(sizeof(SymbolTable));

  // AST stuff
  VariableList *curr_var, *var_list_head = block->variable_list_head;
  ProcedureList *curr_proc, *proc_list_head = block->procedure_list_head;

  // hash stuff
  VariableHashEntry *new_var_entry; 
  ProcHashEntry *new_proc_entry; 

  Identifier ident;

  // add a new variable entry to symbol table for each variable in block
  DL_FOREACH(var_list_head, curr_var) {
    ident = curr_var->variable->name;

    exit_with_error_if_ident_already_defined(local_table, ident);

    new_var_entry = malloc(sizeof(*new_var_entry));
    if (new_var_entry == NULL) {
      perror("malloc");
      exit(-1);
    }

    new_var_entry->name = curr_var->variable->name;
    new_var_entry->is_const = curr_var->variable->is_const;
    new_var_entry->is_initialized = curr_var->variable->is_initialized;
    new_var_entry->type = TYPE_INT; // We only have int atm

    HASH_ADD_KEYPTR(hh, local_table->variables_hashmap, new_var_entry->name,
                    strlen(new_var_entry->name), new_var_entry);
  }

  // add a new procedure entry to symbol table for each procedure in block
  DL_FOREACH(proc_list_head, curr_proc) {
    ident = curr_proc->procedure->name;

    exit_with_error_if_ident_already_defined(local_table, ident);

    new_proc_entry = malloc(sizeof(*new_proc_entry));
    if (new_proc_entry == NULL) {
      perror("malloc");
      exit(-1);
    }

    new_proc_entry->name = ident;
    new_proc_entry->local_table =
        new_symbol_table_from_block(curr_proc->procedure->block);

    HASH_ADD_KEYPTR(hh, local_table->procedures_hashmap, new_proc_entry->name,
                    strlen(new_proc_entry->name), new_proc_entry);
  }
  return local_table;
}

void exit_with_error_if_ident_already_defined(SymbolTable *table,
                                              Identifier ident) {

  SymbolTable *curr_table = table;

  // They should stay NULL throughout when there is no previous definition of
  // ident
  VariableHashEntry *existing_var_entry = NULL;
  ProcHashEntry *existing_proc_entry = NULL;

  while (curr_table != NULL) {

    HASH_FIND_STR(curr_table->variables_hashmap, ident, existing_var_entry);
    if (existing_var_entry != NULL) {
      fprintf(stderr, "Variable \"%s\" was already defined previously\n",
              ident);
      exit(-3);
    }

    HASH_FIND_STR(curr_table->procedures_hashmap, ident, existing_proc_entry);
    if (existing_proc_entry != NULL) {
      fprintf(stderr,
              "Variable with name \"%s\" has the same name as a procedure "
              "previously defined.\n",
              ident);
      exit(-3);
    }

    curr_table = curr_table->outer_scope;
  }
}



