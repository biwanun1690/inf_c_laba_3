#include "sort.h"
#include <stdlib.h>

void insertion_sort_stack(Stack* stack) {
    if (is_empty(stack)) return;
    
    Stack* sorted = create_stack();
    Stack* temp = create_stack();
    
    while (!is_empty(stack)) {
        int val = pop(stack);
        
        while (!is_empty(sorted) && sorted->head->data < val) {
            push(temp, pop(sorted));
        }
        
        push(sorted, val);
        
        while (!is_empty(temp)) {
            push(sorted, pop(temp));
        }
    }
    
    while (!is_empty(sorted)) {
        push(stack, pop(sorted));
    }
    
    free_stack(temp);
    free_stack(sorted);
}

void split_stack(Stack* stack, Stack* first, Stack* second) {
    int toggle = 0;
    while (!is_empty(stack)) {
        if (toggle == 0) {
            push(first, pop(stack));
        } else {
            push(second, pop(stack));
        }
        toggle = 1 - toggle;
    }
}

void merge_sorted_stacks(Stack* first, Stack* second, Stack* result) {
    Stack* temp = create_stack();
    
    while (!is_empty(first) && !is_empty(second)) {
        if (first->head->data <= second->head->data) {
            push(temp, pop(first));
        } else {
            push(temp, pop(second));
        }
    }
    
    while (!is_empty(first)) {
        push(temp, pop(first));
    }
    while (!is_empty(second)) {
        push(temp, pop(second));
    }
    
    while (!is_empty(temp)) {
        push(result, pop(temp));
    }
    
    free_stack(temp);
}

void merge_sort_recursive(Stack* stack) {
    if (is_empty(stack)) return;
    
    int val = pop(stack);
    if (is_empty(stack)) {
        push(stack, val);
        return;
    }
    push(stack, val);
    
    Stack* first = create_stack();
    Stack* second = create_stack();
    
    split_stack(stack, first, second);
    
    merge_sort_recursive(first);
    merge_sort_recursive(second);
    
    merge_sorted_stacks(first, second, stack);
    
    free_stack(first);
    free_stack(second);
}

void merge_sort_stack(Stack* stack) {
    merge_sort_recursive(stack);
}