#ifndef CODE_GEN_H
#define CODE_GEN_H

#include "program.h"
#include "semantic_static_analysis.h"

// Should run after semantic checks for program as that also creates the
// corresponding symbol table
// The base name will be concatenated with ".cl0"
void generate_code(Program *program, SymbolTable *table,
                   const char *output_file_base_name);

#endif // CODE_GEN_H
