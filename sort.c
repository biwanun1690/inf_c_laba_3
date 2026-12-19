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

static void split_stack(Stack* stack, Stack* first, Stack* second) {
    int size = get_size(stack);
    int half = size / 2;
    
    for (int i = 0; i < half; i++) {
        push(first, pop(stack));
    }
    while (!is_empty(stack)) {
        push(second, pop(stack));
    }
}

static void merge_sorted_stacks(Stack* first, Stack* second, Stack* result) {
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

static void merge_sort_recursive(Stack* stack) {
    if (is_empty(stack) || get_size(stack) <= 1) return;
    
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