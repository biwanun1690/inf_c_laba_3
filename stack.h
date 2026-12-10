#ifndef STACK_H
#define STACK_H

typedef struct {
    int *data;
    int top;
    int capacity;
} Stack;

Stack* create_stack(int capacity);
void push(Stack* s, int value);
int pop(Stack* s);
int is_empty(Stack* s);
void free_stack(Stack* s);
int get_size(Stack* s);
int* get_array(Stack* s);

#endif