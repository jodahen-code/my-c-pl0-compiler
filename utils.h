#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

/**
 * Print indentation spaces (2 spaces per level).
 * Usage: print_indent(3);  // prints 6 spaces
 */
#define print_indent(indent) \
    do { \
        for (int _i = 0; _i < (indent); _i++) \
            printf("  "); \
    } while (0)

#endif /* UTILS_H */
