#include "file_io.h"
#include <stdio.h>
#include <stdlib.h>

void write_to_file(const char *filename, int *arr, int n) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror("Ошибка открытия файла для записи");
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d ", arr[i]);
    }
    fprintf(f, "\n");
    fclose(f);
}

int read_from_file(const char *filename, int **arr) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("Ошибка открытия файла для чтения");
        return 0;
    }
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