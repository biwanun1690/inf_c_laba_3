#include "file_io.h"
#include <stdio.h>
#include <stdlib.h>

void write_stack_to_file(const char *filename, Stack* s) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror("Ошибка открытия файла для записи");
        return;
    }
    
    int size = get_size(s);
    if (size == 0) {
        fclose(f);
        return;
    }
    
    int* temp_arr = malloc(size * sizeof(int));
    
    for (int i = 0; i < size; i++) {
        temp_arr[i] = pop(s);
    }
    
    for (int i = size - 1; i >= 0; i--) {
        fprintf(f, "%d ", temp_arr[i]);
    }
    fprintf(f, "\n");
    
    for (int i = size - 1; i >= 0; i--) {
        push(s, temp_arr[i]);
    }
    
    free(temp_arr);
    fclose(f);
}

int read_file_to_stack(const char *filename, Stack* s) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("Ошибка открытия файла для чтения");
        return 0;
    }
    
    int val;
    int count = 0;
    while (fscanf(f, "%d", &val) == 1) {
        push(s, val);
        count++;
    }
    
    fclose(f);
    return count;
}