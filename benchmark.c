#include "benchmark.h"

#include "fileio.h"
#include "sort.h"
#include "stack.h"

#include <stdio.h>
#include <stdlib.h>

#include <windows.h>

double measure_sort(const char *filename, int use_merge)
{
    FILE *input = fopen(filename, "r");
    Stack *stack = stack_create();
    io_read_stack(input, stack);
    fclose(input);

    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    LARGE_INTEGER start;
    LARGE_INTEGER finish;
    QueryPerformanceCounter(&start);
    if (use_merge) {
        stack_sort_merge(stack);
    } else {
        stack_sort_insertion(stack);
    }
    QueryPerformanceCounter(&finish);
    stack_destroy(stack);

    return (double)(finish.QuadPart - start.QuadPart) * 1000.0 /
           (double)frequency.QuadPart;
}

void benchmark_one_file(FILE *results, const char *filename, int count)
{
    printf("Замер для %d чисел...\n", count);
    fflush(stdout);

    double insertion_ms = measure_sort(filename, 0);
    double merge_ms = measure_sort(filename, 1);

    fprintf(results, "%d,%.6f,%.6f\n", count, insertion_ms, merge_ms);
    printf("%d чисел: вставки %.3f мс, слияние %.3f мс\n",
           count, insertion_ms, merge_ms);
}

void run_benchmark(void)
{
    FILE *results = fopen("benchmark_results.csv", "w");
    fprintf(results, "count,insertion_ms,merge_ms\n");

    for (int count = 2; count <= 100; ++count) {
        char filename[64];
        sprintf(filename, "test_data/%d.txt", count);
        benchmark_one_file(results, filename, count);
    }

    benchmark_one_file(results, "test_data/250.txt", 250);
    benchmark_one_file(results, "test_data/500.txt", 500);
    benchmark_one_file(results, "test_data/750.txt", 750);
    benchmark_one_file(results, "test_data/1000.txt", 1000);
    benchmark_one_file(results, "test_data/1250.txt", 1250);
    benchmark_one_file(results, "test_data/1500.txt", 1500);
    benchmark_one_file(results, "test_data/1750.txt", 1750);
    benchmark_one_file(results, "test_data/2000.txt", 2000);

    fclose(results);
    system("python plot_benchmark.py");
    printf("Результаты записаны в benchmark_results.csv\n");
}
