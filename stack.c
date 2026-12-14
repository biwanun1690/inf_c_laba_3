#include "stack.h"
#include <stdlib.h>

Stack* create_stack(void) {
    Stack* s = (Stack*)malloc(sizeof(Stack));
    s->head = NULL;
    return s;
}

void push(Stack* stack, int val) {
    Elem* new_elem = (Elem*)malloc(sizeof(Elem));
    new_elem->data = val;
    new_elem->next = stack->head;
    stack->head = new_elem;
}

int pop(Stack* stack) {
    if (is_empty(stack)) return -1;
    Elem* t = stack->head;
    int val = t->data;
    stack->head = t->next;
    free(t);
    return val;
}

int is_empty(Stack* stack) {
    return stack->head == NULL;
}

void free_stack(Stack* stack) {
    while (!is_empty(stack)) {
        pop(stack);
    }
    free(stack);
}

int get_size(Stack* stack) {
    int count = 0;
    Elem* curr = stack->head;
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

void reverse_stack(Stack* stack) {
    Elem* prev = NULL;
    Elem* curr = stack->head;
    Elem* next = NULL;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    stack->head = prev;
}