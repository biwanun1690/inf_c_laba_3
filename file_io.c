#include "file_io.h"
#include <stdio.h>
#include <stdlib.h>

void print_stack(Stack* stack) {
    Elem* curr = stack->head;
    if (curr == NULL) {
        printf("Пусто\n");
        return;
    }
    while (curr != NULL) {
        printf("%d ", curr->data);
        curr = curr->next;
    }
    printf("\n");
}

void write_stack_to_file(const char *filename, Stack* stack) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror("Ошибка открытия файла для записи");
        return;
    }
    Elem* curr = stack->head;
    while (curr != NULL) {
        fprintf(f, "%d ", curr->data);
        curr = curr->next;
    }
    fprintf(f, "\n");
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
    
    reverse_stack(stack);
    return count;
}