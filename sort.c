#include "sort.h"
#include <stdlib.h>

int peek(Stack* stack) { // return stack->head->data;
    if (stack->head == NULL) return -1;
    
    int val = pop(stack);
    push(stack, val);
    return val;
}


void insertion_sort_stack(Stack* stack) {
    if (stack->head == NULL) return;
    
    Stack* sorted = (Stack*)malloc(sizeof(Stack)); sorted->head = NULL;
    Stack* temp = (Stack*)malloc(sizeof(Stack)); temp->head = NULL;
    
    while (stack->head != NULL) {
        int val = pop(stack);
        
        while (sorted->head != NULL && peek(sorted) < val) push(temp, pop(sorted));
        
        push(sorted, val);
        
        while (temp->head != NULL) push(sorted, pop(temp));
    }
    
    while (sorted->head != NULL) push(stack, pop(sorted));
    
    while (temp->head != NULL) {pop(temp);} free(temp);
    while (sorted->head != NULL) {pop(sorted);} free(sorted);
}

void split_stack(Stack* stack, Stack* first, Stack* second) {
    int toggle = 0;
    while (stack->head != NULL) {
        if (toggle == 0)
            push(first, pop(stack));
        else
            push(second, pop(stack));
        toggle = 1 - toggle;
    }
}

void merge_sorted_stacks(Stack* first, Stack* second, Stack* ans) {
    Stack* temp = (Stack*)malloc(sizeof(Stack)); temp->head = NULL;
    
    while (first->head != NULL && second->head != NULL) {
        if (peek(first) <= peek(second))
            push(temp, pop(first));
        else
            push(temp, pop(second));
    }
    
    while (first->head != NULL) push(temp, pop(first));
    while (second->head != NULL) push(temp, pop(second));
    
    while (temp->head != NULL) push(ans, pop(temp));
    while (temp->head != NULL) {pop(temp);} free(temp);
}

void merge_sort_stack(Stack* stack) {
    if (stack->head == NULL) return;
    
    int val = pop(stack);
    if (stack->head == NULL) {
        push(stack, val); 
        return;
    }
    push(stack, val);
    
    Stack* first = (Stack*)malloc(sizeof(Stack)); first->head = NULL;
    Stack* second = (Stack*)malloc(sizeof(Stack)); second->head = NULL;
    
    split_stack(stack, first, second);
    
    merge_sort_stack(first);
    merge_sort_stack(second);
    
    merge_sorted_stacks(first, second, stack);
    
    while (first->head != NULL) {pop(first);} free(first);
    while (second->head != NULL) {pop(second);} free(second);
}