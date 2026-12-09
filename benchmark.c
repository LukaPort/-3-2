#include "benchmark.h"

#include "fileio.h"
#include "sort.h"
#include "stack.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

double measure_sort(const char *filename, int use_merge)
{
    double total_seconds = 0.0;

    for (int trial = 0; trial < 15; ++trial) {
        FILE *input = fopen(filename, "r");
        Stack *stack = stack_create();
        io_read_stack(input, stack);
        fclose(input);

        clock_t start = clock();
        if (use_merge) {
            stack_sort_merge(stack);
        } else {
            stack_sort_insertion(stack);
        }
        clock_t finish = clock();

        total_seconds += (double)(finish - start) / CLOCKS_PER_SEC;
        stack_destroy(stack);
    }

    return total_seconds * 1000.0 / 15.0;
}

void benchmark_one_file(FILE *results, const char *filename, int count)
{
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
