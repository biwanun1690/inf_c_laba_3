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


void reverse_stack(Stack* stack) {
    Stack* temp = create_stack();
    
    while (!is_empty(stack)) {
        push(temp, pop(stack));
    }
    
    while (!is_empty(temp)) {
        push(stack, pop(temp));
    }
    
    free_stack(temp);
}