#ifndef SEMANTIC_STATIC_ANALYSIS_H
#define SEMANTIC_STATIC_ANALYSIS_H

// notes
// typen gibt es hier nicht wirklich. nur int

#include "program.h"
#include "uthash.h"
#include <stdbool.h>

// forward declarations
typedef struct SymbolTable SymbolTable;
typedef struct ProcedureInfo ProcedureInfo;

typedef enum Type { TYPE_UNDEFINED, TYPE_INT } Type;

typedef char* Identifier;

typedef struct VariableHashEntry {
  Identifier name; // key
  bool is_const;
  bool is_initialized;
  Type type;
  UT_hash_handle hh;
} VariableHashEntry;

typedef struct ProcHashEntry {
  Identifier name; // key
  SymbolTable *local_table;
  UT_hash_handle hh;
} ProcHashEntry;


typedef struct SymbolTable {
  SymbolTable *outer_scope; // as a pointer to mimic optional with NULL
  VariableHashEntry *variables_hashmap; 
  ProcHashEntry *procedures_hashmap;
} SymbolTable;

SymbolTable *new_symbol_table_from_program_ast(Program *program);

SymbolTable* semantic_static_analysis(Program* program);


void free_symbol_table(SymbolTable *table);
void print_symbol_table(SymbolTable *table, int indent);

#endif // SEMANTIC_STATIC_ANALYSIS_H
