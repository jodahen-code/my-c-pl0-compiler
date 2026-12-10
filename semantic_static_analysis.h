#ifndef SEMANTIC_STATIC_ANALYSIS_H
#define SEMANTIC_STATIC_ANALYSIS_H

// notes
// typen gibt es hier nicht wirklich. nur int

#include <stdbool.h>
#include <stdint.h>

#include "program.h"
#include "uthash.h"
#include "variable.h"

// forward declarations
typedef struct SymbolTable SymbolTable;
typedef struct ProcedureInfo ProcedureInfo;

typedef char *Identifier;

typedef struct VariableHashEntry {
  Identifier name; // key
  bool is_const;
  bool is_initialized;
  Type type;
  VarTypeUnion as;

  union {
    uint16_t const_index;
    struct {
      uint16_t stack_offset;
      uint16_t proc_index;
    } proc_addr;
  } addr;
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

  // for codegen, the index of the procedure, this SymbolTable belongs to
  uint16_t proc_index;
  uint16_t amount_local_variables;
  uint16_t proc_size_bytes;
} SymbolTable;

SymbolTable *new_symbol_table_from_program_ast(Program *program);

SymbolTable *semantic_static_analysis(Program *program);

void free_symbol_table(SymbolTable *table);
void print_symbol_table(SymbolTable *table, int indent);

VariableHashEntry *find_var_in_scope(SymbolTable *table, Identifier ident);
ProcHashEntry *find_proc_in_scope(SymbolTable *table, Identifier ident);

#endif // SEMANTIC_STATIC_ANALYSIS_H
