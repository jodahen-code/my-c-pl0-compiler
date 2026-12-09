#ifndef CODE_GEN_H
#define CODE_GEN_H

#include "program.h"
#include "semantic_static_analysis.h"

// NEEDS to run only after semantic_static_analysis
void generate_code(Program *program, SymbolTable *table);

#endif // CODE_GEN_H
