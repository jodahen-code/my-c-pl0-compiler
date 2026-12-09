#ifndef DYN_ARR_H
#define DYN_ARR_H

#include <stddef.h>
typedef struct DynArr {
  void *elements;
  size_t esize;
  size_t size;
  size_t cap;

} DynArr;

DynArr *new_dyn_arr(size_t esize, size_t initial_cap);

void dyn_arr_append(DynArr *dyn_arr, void *element);
void dyn_arr_prepend(DynArr *dyn_arr, void *element);
void clear_dyn_arr(DynArr *dyn_arr);
void free_dyn_arr(DynArr *dyn_arr);
#endif // DYN_ARR_H
