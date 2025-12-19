#ifndef ARRAY_H
#define ARRAY_H

#include "mem.h"

/* Simple array descriptor backed by the mem library */
struct array {
    int elements;  /* number of elements currently stored (0..capacity) */
    int addr;      /* base address returned by mem_alloc (may be non-zero) */
};

/* Allocate backing space for 'size' ints using mem_alloc; elements=0. */
struct array *array_new(int size);

/* Return the value at index; 0 <= index < elements. */
int array_get(struct array *ptr, int index);

/* Insert value at the front (index 0), shifting existing elements right. */
void array_push(struct array *ptr, int value);

/* Append value at the end. */
void array_append(struct array *ptr, int value);

/* Undo array_push: remove first element, shifting left. */
void array_pop(struct array *ptr);

/* Undo array_append: remove last element. */
void array_truncate(struct array *ptr);

/* Free the backing block with mem_free and then free the descriptor. */
void array_free(struct array *ptr);

#endif /* ARRAY_H */
