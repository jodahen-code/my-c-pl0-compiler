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

// Appends all elements of tail to the end of head. And returns a pointer to the
// new array. Takes ownership of both.
//
//
//
// tail is NULL: nothing changes.
// head is NULL but tail isn't: return tail.
//
// If head element size differs from tail. panic
// If head ptr == tail ptr. panic. not cool bro
// this function is not intended to be used this way anyway If tail size is 0
// then simply head is returned If head size is zero but tail isn't then return
// tail
//
//
//
// Else realloc head to fit tail and return pointer to new array
DynArr *dyn_arr_concat(DynArr *head, DynArr *tail);

#endif // DYN_ARR_H
