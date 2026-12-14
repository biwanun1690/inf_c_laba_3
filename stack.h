#ifndef STACK_H
#define STACK_H

typedef struct elem {
    int data;
    struct elem* next;
} Elem;

typedef struct {
    Elem* head;
} Stack;

Stack* create_stack(void);
void push(Stack* stack, int value);
int pop(Stack* stack);
int is_empty(Stack* stack);
void free_stack(Stack* stack);
int get_size(Stack* stack);
void reverse_stack(Stack* stack);

#endif