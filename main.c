#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <unistd.h>
#include "stack.h"
#include "sort.h"
#include "file_io.h"

#define DEFAULT_FILENAME "data.txt"

void reverse_stack(Stack* stack) {
    Stack* temp = (Stack*)malloc(sizeof(Stack)); temp->head = NULL;
    while (stack->head != NULL) push(temp, pop(stack));
    while (temp->head != NULL) push(stack, pop(temp));
    while (temp->head != NULL) {pop(temp);} free(temp);
}

int choose_sort_method() {
    int choice = 0;
    while (choice != 1 && choice != 2) {
        printf("\nВыберите метод сортировки:\n");
        printf("  1 - Прямое включение\n");
        printf("  2 - Слияние\n");
        printf("Ваш выбор: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода. Попробуйте ещё раз.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            choice = 0;
        } else {
            if (choice != 1 && choice != 2) {
                printf("Неверный выбор. Введите 1 или 2.\n");
            }
        }
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return choice;
}

void apply_sort(Stack* stack, int method) {
    if (method == 1) {
        printf("Применяется сортировка прямым включением...\n");
        insertion_sort_stack(stack);
    } else {
        printf("Применяется сортировка слиянием...\n");
        merge_sort_stack(stack);
    }
    reverse_stack(stack);
}

void process_input() {
    printf("Введите последовательность чисел через пробел:\n");
    Stack* stack = (Stack*)malloc(sizeof(Stack)); stack->head = NULL;
    char line[4096];
    
    if (fgets(line, sizeof(line), stdin)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            push(stack, atoi(token));
            token = strtok(NULL, " \n");
        }
    }
    
    if (stack->head == NULL) {
        printf("Пустой ввод.\n");
        while (stack->head != NULL) {pop(stack);} free(stack);
        return;
    }
        
    printf("Исходный ряд: ");
    print_stack(stack);
    
    write_stack_to_file(DEFAULT_FILENAME, stack);
    
    int method = choose_sort_method();
    apply_sort(stack, method);
    
    printf("Отсортированный ряд: ");
    print_stack(stack);
    
    write_stack_to_file("sorted_data.txt", stack);
    
    while (stack->head != NULL) {pop(stack);} free(stack);
}

void process_file(char filename[]) {
    Stack* stack = (Stack*)malloc(sizeof(Stack)); stack->head = NULL;
    if (read_file_to_stack(filename, stack) == 0) {
        printf("Файл пуст или не найден.\n");
        while (stack->head != NULL) {pop(stack);} free(stack);
        return;
    }
    
    printf("Предыдущий введенный ряд: ");
    print_stack(stack);
    
    int method = choose_sort_method();
    apply_sort(stack, method);
    
    printf("Отсортированный ряд: ");
    print_stack(stack);
    
    while (stack->head != NULL) {pop(stack);} free(stack);
}

int main(int argc, char *argv[]) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    if (argc > 1) {
        if (argc == 3 && strcmp(argv[1], "--file") == 0) {
            process_file(argv[2]);
        }
        else if (argc > 3) {
            fprintf(stderr, "Ошибка: слишком много аргументов.\n");
            fprintf(stderr, "Использование: %s [--file <имя_файла>]\n", argv[0]);
            return 1;
        }
        else {
            fprintf(stderr, "Ошибка: неизвестный флаг '%s'.\n", argv[1]);
            fprintf(stderr, "Использование: %s [--file <имя_файла>]\n", argv[0]);
            return 1;
        }
    }
    else {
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