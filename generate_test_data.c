#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#endif

typedef struct {
    char name[64];
    int start;
    int end;
    int step;
} Range;

int main() {
    Range ranges[] = {
        {"range_10_100", 10, 100, 10},
        {"range_100_300", 100, 300, 25},
        {"range_300_1000", 300, 1000, 50},
        {"range_1000_3000", 1000, 3000, 200},
        {"range_3000_10000", 3000, 10000, 500},
        {"range_10000_30000",10000, 30000, 2000},
        {"range_30000_100000",30000, 100000, 5000}
    };
    int num_ranges = sizeof(ranges) / sizeof(ranges[0]);

    srand((unsigned int)time(NULL));
    MKDIR("test_data");

    int total = 0;
    for (int i = 0; i < num_ranges; i++) {
        char dir_path[256];
        sprintf(dir_path, "test_data/%s", ranges[i].name);
        MKDIR(dir_path);

        printf("=== %s (%d..%d, шаг %d) ===\n",
               ranges[i].name, ranges[i].start, ranges[i].end, ranges[i].step);

        for (int n = ranges[i].start; n <= ranges[i].end; n += ranges[i].step) {
            char file_path[256];
            sprintf(file_path, "test_data/%s/%d.txt", ranges[i].name, n);

            FILE *f = fopen(file_path, "w");
            if (!f) { printf("  Ошибка: %s\n", file_path); continue; }
            for (int j = 0; j < n; j++)
                fprintf(f, "%d ", rand() % 100000);
            fclose(f);

            total++;
            printf("  + %s\n", file_path);
        }
        printf("\n");
    }
    printf("Всего файлов: %d\n", total);
    return 0;
}