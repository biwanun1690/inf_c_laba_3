#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"
#include "sort.h"
#include "file_io.h"
#include <windows.h>
#include <unistd.h>

#define DEFAULT_FILENAME "data.txt"

void print_array(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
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
    
    int *arr = get_array(s);
    
    printf("Исходный ряд: ");
    print_array(arr, n);
    
    write_to_file(DEFAULT_FILENAME, arr, n);
    
    insertion_sort(arr, n);
    
    printf("Отсортированный ряд: ");
    print_array(arr, n);
    
    write_to_file("sorted_data.txt", arr, n);
    
    free_stack(s);
}

void process_file(const char *filename) {
    int *arr;
    int n = read_from_file(filename, &arr);
    if (n == 0) {
        printf("Файл пуст или не найден.\n");
        return;
    }
    
    printf("Предыдущий введенный ряд: ");
    print_array(arr, n);
    
    int *sorted_arr = malloc(n * sizeof(int));
    for(int i = 0; i < n; i++) sorted_arr[i] = arr[i];
    
    insertion_sort(sorted_arr, n);
    
    printf("Отсортированный ряд: ");
    print_array(sorted_arr, n);
    
    free(arr);
    free(sorted_arr);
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