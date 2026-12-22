#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sys/time.h>
#include "stack.h"
#include "sort.h"

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#endif

#define MIN_RUNS 3
#define MAX_RUNS 10

typedef struct {
    char name[64];
    int start, end, step;
} Range;

double get_time(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1e6;
}

void reverse_stack(Stack* stack) {
    Stack* temp = (Stack*)malloc(sizeof(Stack)); temp->head = NULL;
    while (stack->head != NULL) push(temp, pop(stack));
    while (temp->head != NULL) push(stack, pop(temp));
    while (temp->head != NULL) {pop(temp);} free(temp);
}

Stack* copy_stack(Stack* stack) {
    Stack* dst = (Stack*)malloc(sizeof(Stack)); dst->head = NULL;
    Stack* temp = (Stack*)malloc(sizeof(Stack)); temp->head = NULL;
    while (stack->head != NULL) push(temp, pop(stack));
    while (temp->head != NULL) {
        int v = pop(temp);
        push(stack, v);
        push(dst, v);
    }
    while (temp->head != NULL) {pop(temp);} free(temp);
    return dst;
}

int load_file(char path[], Stack* st) {
    FILE* f = fopen(path, "r");
    if (!f) return 0;
    int v, c = 0;
    while (fscanf(f, "%d", &v) == 1) {push(st, v); c++;}
    fclose(f);
    reverse_stack(st);
    return c;
}

int choose_runs(int n) {
    if (n <= 1000) return MAX_RUNS;
    if (n <= 5000) return 8;
    if (n <= 10000) return 5;
    if (n <= 30000) return 3;
    return 3;
}

int main(void) {
    Range ranges[] = {
        {"range_10_100", 10, 100, 10},
        {"range_100_300", 100, 300, 25},
        {"range_300_1000", 300, 1000, 50},
        {"range_1000_3000", 1000, 3000, 200},
        {"range_3000_10000", 3000, 10000, 500},
        {"range_10000_30000",10000, 30000, 2000},
        {"range_30000_100000",30000, 100000, 5000}
    };
    int nr = sizeof(ranges)/sizeof(ranges[0]);

    MKDIR("results");
    FILE* csv = fopen("results/benchmark_results.csv", "w");
    if (!csv) { printf("Не удалось создать CSV\n"); return 1; }
    fprintf(csv, "Range,Size,Runs,InsMean,InsStd,MergeMean,MergeStd\n");

    for (int i = 0; i < nr; i++) {
        printf("\n=== %s ===\n", ranges[i].name);
        for (int n = ranges[i].start; n <= ranges[i].end; n += ranges[i].step) {
            char path[256];
            sprintf(path, "test_data/%s/%d.txt", ranges[i].name, n);

            Stack* base = (Stack*)malloc(sizeof(Stack)); base->head = NULL;
            if (load_file(path, base) == 0) { while (base->head != NULL) {pop(base);} free(base); continue; }

            int runs = choose_runs(n);
            double* ti = malloc(runs * sizeof(double));
            double* tm = malloc(runs * sizeof(double));

            for (int r = 0; r < runs; r++) {
                Stack* s1 = copy_stack(base);
                Stack* s2 = copy_stack(base);

                double t0 = get_time();
                insertion_sort_stack(s1);
                ti[r] = get_time() - t0;

                t0 = get_time();
                merge_sort_stack(s2);
                tm[r] = get_time() - t0;

                while (s1->head != NULL) {pop(s1);} free(s1);
                while (s2->head != NULL) {pop(s2);} free(s2);
            }

            double mi = 0, mm = 0;
            for (int r = 0; r < runs; r++) { mi += ti[r]; mm += tm[r]; }
            mi /= runs; mm /= runs;

            double si = 0, sm = 0;
            for (int r = 0; r < runs; r++) {
                si += (ti[r]-mi)*(ti[r]-mi);
                sm += (tm[r]-mm)*(tm[r]-mm);
            }
            si = sqrt(si / (runs - 1));
            sm = sqrt(sm / (runs - 1));

            printf("  n=%-6d runs=%d  Ins: %.6f±%.6f  Merge: %.6f±%.6f\n",
                   n, runs, mi, si, mm, sm);

            fprintf(csv, "%s,%d,%d,%.9f,%.9f,%.9f,%.9f\n",
                    ranges[i].name, n, runs, mi, si, mm, sm);
            fflush(csv);

            free(ti); free(tm);
            while (base->head != NULL) {pop(base);} free(base);
        }
    }
    fclose(csv);
    printf("\nГотово: results/benchmark_results.csv\n");
    return 0;
}