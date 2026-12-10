#include "parser.h"
#include "code_gen.h"
#include "grammar.tab.h" /* For yyparse, yylex, yyerror */
#include "lexer.h"
#include "program.h"
#include "semantic_static_analysis.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* Forward declarations of external functions from grammar.y */
extern void yy_delete_buffer(struct yy_buffer_state *buffer);

/**
 * Check if a file exists and is readable.
 */
static bool file_exists(const char *path) {
  struct stat buffer;
  return (stat(path, &buffer) == 0);
}

/**
 * Parse from a file.
 * Returns 0 on success, non-zero on error.
 */
static int parse_file(const char *input_filename) {
  FILE *fp = fopen(input_filename, "r");
  if (!fp) {
    fprintf(stderr, "Error: Cannot open file '%s'\n", input_filename);
    return 1;
  }

  // Determine output filename based on input filename
  char output_filename[1024];
  if (input_filename != NULL) {
    // Copy input filename up to the last '.' or end
    size_t len = strlen(input_filename);
    const char *dot = strrchr(input_filename, '.');
    if (dot != NULL) {
      size_t base_len = dot - input_filename;
      strncpy(output_filename, input_filename, base_len);
      output_filename[base_len] = '\0';
    } else {
      strcpy(output_filename, input_filename);
    }
    strcat(output_filename, ".cl0");
  } else {
    strcpy(output_filename, "out.cl0");
  }

  /* Read entire file into memory */
  fseek(fp, 0, SEEK_END);
  long file_size = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  char *content = malloc(file_size + 1);
  if (!content) {
    fprintf(stderr, "Error: Memory allocation failed\n");
    fclose(fp);
    return 1;
  }

  size_t bytes_read = fread(content, 1, file_size, fp);
  content[bytes_read] = '\0';
  fclose(fp);

  /* Parse the content */
  Program *program;
  struct yy_buffer_state *b =
      yy_scan_string(content); // yylex on the content string instead of stdin
  if (yyparse(&program) == 0) {
    SymbolTable *table = semantic_static_analysis(program);
    // print_symbol_table(table, 0);
    generate_code(program, table, output_filename);
    free_program(program);
    free_symbol_table(table);
  }
  yy_delete_buffer(b);
  free(content);
  return 0;
}

/**
 * Parse from stdin ( REPL mode ).
 * Returns 0 on success, non-zero on error.
 */
static int parse_stdin(void) {
  Program *program;
  printf("Pl0 Interpreter.\n");

  char buffer[1024];
  while (1) {
    printf("> ");
    fflush(stdout);

    if (!fgets(buffer, sizeof(buffer), stdin))
      break;

    if (buffer[0] == '\n') {
      printf("Ende.\n");
      break;
    }

    /* Each line parsed from string */
    struct yy_buffer_state *b = yy_scan_string(buffer);
    if (yyparse(&program) == 0) {
      SymbolTable *table = semantic_static_analysis(program);
      // print_symbol_table(table, 0);
      generate_code(program, table, NULL);
      free_program(program);
      free_symbol_table(table);
    }
    yy_delete_buffer(b);
  }

  return 0;
}

/**
 * Main function that decides whether to parse a file or stdin.
 *
 * @param argc Argument count from main
 * @param argv Argument vector from main
 * @return 0 on success, non-zero on error
 */
int parse_from_file_or_stdin(int argc, char *argv[]) {
  /* If a file argument is provided, parse that file */
  if (argc > 1) {
    const char *filename = argv[1];

    if (file_exists(filename)) {
      return parse_file(filename);
    } else {
      fprintf(stderr, "Error: File '%s' does not exist\n", filename);
      return 1;
    }
  }

  /* Otherwise, fall back to stdin (REPL mode) */
  return parse_stdin();
}
