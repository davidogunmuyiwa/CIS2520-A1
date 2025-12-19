#include <stdlib.h>
#include <assert.h>
#include "list.h"
#include "mem.h"

struct list *list_new(void) {
    struct list *L = (struct list *)malloc(sizeof(struct list));
    if (!L) return NULL;
    L->head = 0;
    L->current = 0;
    return L;
}

void list_start(struct list *list) {
    assert(list != NULL);
    list->current = list->head;
}

void list_next(struct list *list) {
    assert(list != NULL);
    if (list->current != 0) {
        list->current = get_next(list->current);
    }
}

int list_get(struct list *list) {
    assert(list != NULL);
    assert(list->current != 0);
    return get_value(list->current);
}

void list_push(struct list *list, int value) {
    assert(list != NULL);
    int node = mem_alloc(1);       /* allocate one node */
    set_value(node, value);
    set_next(node, list->head);
    list->head = node;
}

void list_append(struct list *list, int value) {
    assert(list != NULL);
    int node = mem_alloc(1);
    set_value(node, value);
    set_next(node, 0);             /* new tail */

    if (list->head == 0) {
        list->head = node;
        return;
    }
    int n = list->head;
    while (get_next(n) != 0) {
        n = get_next(n);
    }
    set_next(n, node);
}

void list_pop(struct list *list) {
    assert(list != NULL);
    assert(list->head != 0);
    int old = list->head;
    list->head = get_next(old);
    mem_free(old);
    if (list->current == old) list->current = list->head;
}

void list_truncate(struct list *list) {
    assert(list != NULL);
    assert(list->head != 0);

    int n = list->head;
    int prev = 0;
    while (get_next(n) != 0) {
        prev = n;
        n = get_next(n);
    }
    /* n is tail; prev is penultimate (or 0 if single node) */
    if (prev == 0) {
        list->head = 0;
    } else {
        set_next(prev, 0);
    }
    mem_free(n);
    if (list->current == n) list->current = 0;
}

void list_free(struct list *list) {
    if (!list) return;
    int n = list->head;
    while (n != 0) {
        int nxt = get_next(n);
        mem_free(n);
        n = nxt;
    }
    free(list);
}
