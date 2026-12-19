#include "file_io.h"
#include <stdio.h>
#include <stdlib.h>

void print_stack(Stack* stack) {
    if (is_empty(stack)) {
        printf("Пусто\n");
        return;
    }
    
    Stack* temp = create_stack();
    
    while (!is_empty(stack)) {
        push(temp, pop(stack));
    }
    
    while (!is_empty(temp)) {
        int val = pop(temp);
        printf("%d ", val);
        push(stack, val);
    }
    printf("\n");
    
    free_stack(temp);
}

void write_stack_to_file(const char *filename, Stack* stack) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror("Ошибка открытия файла для записи");
        return;
    }
    
    Stack* temp = create_stack();
    
    while (!is_empty(stack)) {
        push(temp, pop(stack));
    }
    
    while (!is_empty(temp)) {
        int val = pop(temp);
        fprintf(f, "%d ", val);
        push(stack, val);
    }
    fprintf(f, "\n");
    
    free_stack(temp);
    fclose(f);
}

int read_file_to_stack(const char *filename, Stack* stack) {
    FILE *f = fopen(filename, "r");
    if (!f) return 0;

    int val, count = 0;
    while (fscanf(f, "%d", &val) == 1) {
        push(stack, val);
        count++;
    }
    fclose(f);
    
    // reverse_stack(stack);
    return count;
}