
#include "dyn_arr.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

DynArr *new_dyn_arr(size_t esize, size_t initial_cap) {

  DynArr *out = malloc(sizeof(*out));
  if (out == NULL) {
    perror("malloc");
    exit(-1);
  }

  out->cap = initial_cap;
  out->esize = esize;
  out->size = 0;
  out->elements = NULL;

  if (esize == 0) {
    return NULL;
  }
  out->elements = malloc(esize * initial_cap);

  return out;
}

void dyn_arr_append(DynArr *dyn_arr, void *element) {
  if (dyn_arr->size >= dyn_arr->cap) {

    dyn_arr->cap = dyn_arr->cap == 0 ? 8 : dyn_arr->cap * 2;
    dyn_arr->elements =
        realloc(dyn_arr->elements, dyn_arr->cap * dyn_arr->esize);
    if (dyn_arr->elements == NULL) {
      perror("realloc");
      exit(-1);
    }
  }

  memcpy((char *)dyn_arr->elements + (dyn_arr->esize * dyn_arr->size), element,
         dyn_arr->esize);
  dyn_arr->size++;
}

void dyn_arr_prepend(DynArr *dyn_arr, void *element) {
  if (dyn_arr->size >= dyn_arr->cap) {

    dyn_arr->cap = dyn_arr->cap == 0 ? 8 : dyn_arr->cap * 2;
    dyn_arr->elements =
        realloc(dyn_arr->elements, dyn_arr->cap * dyn_arr->esize);
    if (dyn_arr->elements == NULL) {
      perror("realloc");
      exit(-1);
    }
  }

  memmove((char *)dyn_arr->elements + dyn_arr->esize, dyn_arr->elements,
          dyn_arr->esize * dyn_arr->size);
  memcpy(dyn_arr->elements, element, dyn_arr->esize);
  dyn_arr->size++;
}

void clear_dyn_arr(DynArr *dyn_arr) { dyn_arr->size = 0; }

void free_dyn_arr(DynArr *dyn_arr) {
  free(dyn_arr->elements);
  free(dyn_arr);
}

DynArr *dyn_arr_concat(DynArr *head, DynArr *tail) {
  if (tail == NULL) {
    return head;
  } else if (head == NULL) {
    return tail;
  }

  // head and tail are not NULL from here
  if (head == tail) {
    fprintf(stderr, "Cannot concatenate DynArr with itself\n");
    exit(EXIT_FAILURE);
  }

  if (head->esize != tail->esize) {
    fprintf(stderr, "Cannot concat two DynArr's of different element sizes\n");
    exit(-3);
  }

  if (tail->size == 0) {
    free_dyn_arr(tail);
    return head;
  } else if (head->size == 0) {
    free_dyn_arr(head);
    return tail;
  }

  // head elements must grow to fit all elements from tail
  head->cap = 2 * (head->size + tail->size);
  void *tmp = realloc(head->elements, head->cap * head->esize);
  if (tmp == NULL) {
    perror("realloc");
    exit(-1);
  }

  head->elements = tmp;

  memcpy((char *)head->elements + head->size * head->esize, tail->elements,
         tail->size * tail->esize);

  head->size += tail->size;
  free_dyn_arr(tail);
  return head;
}
