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

#endif // DYN_ARR_H
