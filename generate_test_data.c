#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int sizes[] = {10, 100, 200, 300, 500, 1000, 3000, 5000, 10000, 20000, 30000, 100000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    srand(time(NULL));
    
    for (int i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        char filename[50];
        sprintf(filename, "test_data_%d.txt", n);
        FILE *f = fopen(filename, "w");
        for (int j = 0; j < n; j++) {
            fprintf(f, "%d ", rand() % 100000);
        }
        fclose(f);
        printf("Создан файл %s\n", filename);
    }
    return 0;
}