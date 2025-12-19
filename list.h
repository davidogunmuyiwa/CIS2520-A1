#ifndef LIST_H
#define LIST_H

#include "mem.h"

/* Singly-linked list backed by the mem library.
   Each node lives at one mem address and stores:
   - value: via get_value(addr) / set_value(addr, v)
   - next : via get_next(addr)  / set_next(addr, next_addr)
*/
struct list {
    int head;     /* address of first node; 0 if empty */
    int current;  /* iteration cursor for start/next/get */
};

struct list *list_new(void);
void list_start(struct list *list);
void list_next(struct list *list);
int  list_get(struct list *list);

void list_push(struct list *list, int value);
void list_append(struct list *list, int value);

void list_pop(struct list *list);
void list_truncate(struct list *list);

void list_free(struct list *list);

#endif /* LIST_H */
