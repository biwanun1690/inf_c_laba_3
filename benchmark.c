#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include "stack.h"
#include "sort.h"

double get_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1000000.0;
}

Stack* copy_stack(Stack* src) {
    Stack* dst = create_stack();
    int size = get_size(src);
    int* arr = (int*)malloc(size * sizeof(int));
    Elem* curr = src->head;
    
    for(int i = 0; i < size; i++) {
        arr[i] = curr->data;
        curr = curr->next;
    }
    for(int i = size - 1; i >= 0; i--) {
        push(dst, arr[i]);
    }
    free(arr);
    return dst;
}

int main() {
    FILE *f = fopen("benchmark_results.csv", "w");
    if (!f) {
        printf("Ошибка: не удалось создать benchmark_results.csv\n");
        return 1;
    }
    fprintf(f, "Size,InsertionSort,MergeSort\n");
    fflush(f);
    
    int sizes[] = {1000, 3000, 5000, 10000, 20000, 30000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    for (int i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        char filename[50];
        sprintf(filename, "test_data_%d.txt", n);
        
        FILE *test = fopen(filename, "r");
        if (!test) {
            printf("Пропуск: файл %s не найден. Запустите generate_test_data.exe\n", filename);
            continue;
        }
        fclose(test);
        
        Stack *s1 = create_stack();
        FILE *data_file = fopen(filename, "r");
        if (!data_file) {
            printf("Ошибка открытия %s\n", filename);
            continue;
        }
        
        int val;
        while (fscanf(data_file, "%d", &val) == 1) {
            push(s1, val);
        }
        fclose(data_file);
        reverse_stack(s1);
        
        Stack *s2 = copy_stack(s1);
        
        printf("Тестирую размер %d...", n);
        fflush(stdout);
        
        double start = get_time();
        insertion_sort_stack(s1);
        double time_ins = get_time() - start;
        
        start = get_time();
        merge_sort_stack(s2);
        double time_merge = get_time() - start;
        
        printf(" Insertion: %.6f сек, Merge: %.6f сек\n", time_ins, time_merge);
        
        fprintf(f, "%d,%.6f,%.6f\n", n, time_ins, time_merge);
        fflush(f);
        
        free_stack(s1);
        free_stack(s2);
    }
    fclose(f);
    printf("Результаты сохранены в benchmark_results.csv\n");
    return 0;
}