#include <stdlib.h>
#include <assert.h>
#include "array.h"
#include "mem.h"

/* Compute mem address for given index relative to array base. */
static inline int base_plus(struct array *ptr, int index) {
    return ptr->addr + index;
}

struct array *array_new(int size) {
    struct array *a = (struct array *)malloc(sizeof(struct array));
    if (!a) return NULL;
    a->addr = mem_alloc(size);   /* base may be non-zero */
    a->elements = 0;
    return a;
}

int array_get(struct array *ptr, int index) {
    assert(ptr != NULL);
    assert(index >= 0 && index < ptr->elements);
    return get_value(base_plus(ptr, index));
}

void array_push(struct array *ptr, int value) {
    assert(ptr != NULL);
    /* shift right: [n-1]->[n], ..., [0]->[1] */
    for (int i = ptr->elements - 1; i >= 0; --i) {
        int v = get_value(base_plus(ptr, i));
        set_value(base_plus(ptr, i + 1), v);
    }
    set_value(base_plus(ptr, 0), value);
    ptr->elements += 1;
}

void array_append(struct array *ptr, int value) {
    assert(ptr != NULL);
    set_value(base_plus(ptr, ptr->elements), value);
    ptr->elements += 1;
}

void array_pop(struct array *ptr) {
    assert(ptr != NULL);
    assert(ptr->elements > 0);
    /* shift left: [1]->[0], ..., [n-1]->[n-2] */
    for (int i = 1; i < ptr->elements; ++i) {
        int v = get_value(base_plus(ptr, i));
        set_value(base_plus(ptr, i - 1), v);
    }
    ptr->elements -= 1;
}

void array_truncate(struct array *ptr) {
    assert(ptr != NULL);
    assert(ptr->elements > 0);
    ptr->elements -= 1;
}

void array_free(struct array *ptr) {
    if (!ptr) return;
    mem_free(ptr->addr);   /* use the signature provided by your official mem.h */
    free(ptr);
}
