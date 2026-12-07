#include <stdio.h>
#include <stdlib.h>

#include "utlist.h"
#include "stringlist.h"

void free_string_list(StringList *list_head) {
  StringList *curr, *tmp;
  DL_FOREACH_SAFE(list_head, curr, tmp) {
    DL_DELETE(list_head, curr);
    free(curr->string);
    free(curr);
  }
}

void print_string_list(StringList *list_head, int indent) {
  StringList *curr;
  DL_FOREACH(list_head, curr) {
    for (int i = 0; i < indent; i++)
      printf("  ");
    printf("String: %s\n", curr->string);
  }
}
