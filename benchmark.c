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

int main() {
    FILE *f = fopen("benchmark_results.csv", "w");
    if (!f) return 1;
    fprintf(f, "Size,InsertionSort,MergeSort\n");
    
    int sizes[] = {1000, 5000, 10000, 20000, 50000, 100000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    for (int i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        char filename[50];
        sprintf(filename, "test_data_%d.txt", n);
        
        Stack *s1 = create_stack(n);
        FILE *data_file = fopen(filename, "r");
        if (!data_file) continue;
        
        int val;
        while (fscanf(data_file, "%d", &val) == 1) {
            push(s1, val);
        }
        fclose(data_file);
        
        Stack *s2 = create_stack(n);
        Stack* temp = create_stack(n);
        int size = get_size(s1);
        for (int j = 0; j < size; j++) {
            int v = pop(s1);
            push(temp, v);
        }
        for (int j = 0; j < size; j++) {
            int v = pop(temp);
            push(s1, v);
            push(s2, v);
        }
        free_stack(temp);
        
        double start = get_time();
        insertion_sort_stack(s1);
        double time_ins = get_time() - start;
        
        start = get_time();
        merge_sort_stack(s2);
        double time_merge = get_time() - start;
        
        fprintf(f, "%d,%f,%f\n", size, time_ins, time_merge);
        printf("Протестирован файл: %s (размер: %d)\n", filename, size);
        
        free_stack(s1);
        free_stack(s2);
    }
    fclose(f);
    return 0;
}