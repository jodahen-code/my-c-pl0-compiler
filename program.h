#ifndef PROGRAM_H
#define PROGRAM_H

#include "block.h"


// Program owns main_block
typedef struct Program {
  Block *main_block;
} Program;

Program *new_program(Block *main_block);
void free_program(Program *prgm);
void print_program(Program *prgm);

#endif
