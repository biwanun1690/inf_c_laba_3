#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"
#include "sort.h"
#include "file_io.h"
#include <windows.h>
#include <unistd.h>

#define DEFAULT_FILENAME "data.txt"

void print_stack(Stack* s) {
    int size = get_size(s);
    if (size == 0) return;
    
    int* temp_arr = malloc(size * sizeof(int));
    
    for (int i = 0; i < size; i++) {
        temp_arr[i] = pop(s);
    }
    
    for (int i = size - 1; i >= 0; i--) {
        printf("%d ", temp_arr[i]);
    }
    printf("\n");
    
    for (int i = size - 1; i >= 0; i--) {
        push(s, temp_arr[i]);
    }
    
    free(temp_arr);
}

void process_input() {
    printf("Введите последовательность чисел через пробел:\n");
    Stack *s = create_stack(10);
    char line[4096];
    
    if (fgets(line, sizeof(line), stdin)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            int val = atoi(token);
            push(s, val);
            token = strtok(NULL, " \n");
        }
    }
    
    int n = get_size(s);
    if (n == 0) {
        printf("Пустой ввод.\n");
        free_stack(s);
        return;
    }
    
    printf("Исходный ряд: ");
    print_stack(s);
    
    write_stack_to_file(DEFAULT_FILENAME, s);
    
    insertion_sort_stack(s);
    
    printf("Отсортированный ряд: ");
    print_stack(s);
    
    write_stack_to_file("sorted_data.txt", s);
    
    free_stack(s);
}

void process_file(const char *filename) {
    Stack *s = create_stack(10);
    int n = read_file_to_stack(filename, s);
    
    if (n == 0) {
        printf("Файл пуст или не найден.\n");
        free_stack(s);
        return;
    }
    
    printf("Предыдущий введенный ряд: ");
    print_stack(s);
    
    Stack *sorted_s = create_stack(10);
    int size = get_size(s);
    
    Stack* temp = create_stack(10);
    for (int i = 0; i < size; i++) {
        int val = pop(s);
        push(temp, val);
    }
    for (int i = 0; i < size; i++) {
        int val = pop(temp);
        push(s, val);
        push(sorted_s, val);
    }
    free_stack(temp);
    
    insertion_sort_stack(sorted_s);
    
    printf("Отсортированный ряд: ");
    print_stack(sorted_s);
    
    free_stack(s);
    free_stack(sorted_s);
}

int main(int argc, char *argv[]) {

    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        process_file(argv[2]);
    } else {
        int repeat;
        do {
            process_input();
            printf("\nПовторить работу? (1 - да, 0 - нет): ");
            if (scanf("%d", &repeat) != 1) break;
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        } while (repeat == 1);
    }
    return 0;
}