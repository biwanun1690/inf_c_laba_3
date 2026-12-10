#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

Stack* create_stack(int capacity) {
    Stack* s = malloc(sizeof(Stack));
    s->data = malloc(capacity * sizeof(int));
    s->top = -1;
    s->capacity = capacity;
    return s;
}

void push(Stack* s, int value) {
    if (s->top >= s->capacity - 1) {
        s->capacity *= 2;
        s->data = realloc(s->data, s->capacity * sizeof(int));
    }
    s->data[++s->top] = value;
}

int pop(Stack* s) {
    if (is_empty(s)) return -1;
    return s->data[s->top--];
}

int is_empty(Stack* s) {
    return s->top == -1;
}

void free_stack(Stack* s) {
    free(s->data);
    free(s);
}

int get_size(Stack* s) {
    return s->top + 1;
}

int* get_array(Stack* s) {
    return s->data;
}