#ifndef STRINGLIST_H
#define STRINGLIST_H

#include "utlist.h"

typedef struct StringList {
  char *string;
  struct StringList *prev;
  struct StringList *next;
} StringList;

void free_string_list(StringList *list_head);
void print_string_list(StringList *list_head, int indent);

#endif
