#include <stdio.h>
#include <stdlib.h>

#include "program.h"

Program *new_program(Block *main_block) {
  Program *prgm = malloc(sizeof(Program));
  prgm->main_block = main_block;
  return prgm;
}

void free_program(Program *prgm) {
  free_block(prgm->main_block);
  free(prgm);
}


void print_program(Program *prgm) {
  printf("Program AST:\n");
  printf("Program root\n");
  print_block(prgm->main_block, 0);
}
