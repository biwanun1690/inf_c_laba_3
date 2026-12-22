#include "stack.h"
#include <stdlib.h>

void push(Stack* stack, int val) {
    Elem* new_elem = (Elem*)malloc(sizeof(Elem));
    new_elem->data = val;
    new_elem->next = stack->head;
    stack->head = new_elem;
}

int pop(Stack* stack) {
    if (stack->head == NULL) return -1;
    Elem* t = stack->head;
    int val = t->data;
    stack->head = t->next;
    free(t);
    return val;
}