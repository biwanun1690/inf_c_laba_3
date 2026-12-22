#include "file_io.h"
#include <stdio.h>
#include <stdlib.h>

void print_stack(Stack* stack) {
    if (stack->head == NULL) {
        printf("Пусто\n"); 
        return;
    }
    
    Stack* temp = (Stack*)malloc(sizeof(Stack)); temp->head = NULL;
    
    while (stack->head != NULL) push(temp, pop(stack));
    
    while (temp->head != NULL) {
        int val = pop(temp);
        printf("%d ", val);
        push(stack, val);
    }
    printf("\n");
    
    while (temp->head != NULL) {pop(temp);} free(temp);
}

void write_stack_to_file(char filename[], Stack* stack) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror("Ошибка открытия файла для записи");
        return;
    }
    
    Stack* temp = (Stack*)malloc(sizeof(Stack)); temp->head = NULL;
    
    while (stack->head != NULL) push(temp, pop(stack));
    
    while (temp->head != NULL) {
        int val = pop(temp);
        fprintf(f, "%d ", val);
        push(stack, val);
    }
    fprintf(f, "\n");
    
    while (temp->head != NULL) {pop(temp);} free(temp);
    fclose(f);
}

int read_file_to_stack(char filename[], Stack* stack) {
    FILE *f = fopen(filename, "r");
    if (!f) return 0;

    int val, c = 0;
    while (fscanf(f, "%d", &val) == 1) {
        push(stack, val);
        c++;
    }
    fclose(f);
    
    return c;
}