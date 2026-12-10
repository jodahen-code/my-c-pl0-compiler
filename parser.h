#ifndef PARSER_H
#define PARSER_H

/**
 * Parse input from either a file or stdin.
 *
 * @param argc Argument count from main
 * @param argv Argument vector from main
 * @return 0 on success, non-zero on error
 */
int parse_from_file_or_stdin(int argc, char *argv[]);

#endif /* PARSER_H */
