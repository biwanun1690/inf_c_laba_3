#ifndef STACK_H
#define STACK_H

typedef struct elem {
    int data;
    struct elem* next;
} Elem;

typedef struct {
    Elem* head;
} Stack;

void push(Stack* stack, int val);
int pop(Stack* stack);

#endif