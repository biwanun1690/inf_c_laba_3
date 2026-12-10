#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include "sort.h"

double get_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1000000.0;
}

int read_from_file(const char *filename, int **arr) {
    FILE *f = fopen(filename, "r");
    if (!f) return 0;
    int capacity = 10;
    int *data = malloc(capacity * sizeof(int));
    int n = 0;
    while (fscanf(f, "%d", &data[n]) == 1) {
        n++;
        if (n >= capacity) {
            capacity *= 2;
            data = realloc(data, capacity * sizeof(int));
        }
    }
    fclose(f);
    *arr = data;
    return n;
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
        
        int *arr1;
        int read_n = read_from_file(filename, &arr1);
        if (read_n == 0) continue;
        
        int *arr2 = malloc(read_n * sizeof(int));
        for(int j = 0; j < read_n; j++) arr2[j] = arr1[j];
        
        double start = get_time();
        insertion_sort(arr1, read_n);
        double time_ins = get_time() - start;
        
        start = get_time();
        merge_sort(arr2, read_n);
        double time_merge = get_time() - start;
        
        fprintf(f, "%d,%f,%f\n", read_n, time_ins, time_merge);
        printf("Протестирован файл: %s\n", filename);
        
        free(arr1);
        free(arr2);
    }
    fclose(f);
    return 0;
}