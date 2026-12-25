#include "benchmark.h"

#include "fileio.h"
#include "sort.h"
#include "stack.h"

#include <stdio.h>
#include <stdlib.h>

#include <windows.h>

double measure_sort_once(char *filename, int use_merge)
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

void measure_sort(char *filename, int use_merge, double *median_ms,
                  double *q1_ms, double *q3_ms)
{
    double measurements[31];

    for (int trial = 0; trial < 31; ++trial) {
        measurements[trial] = measure_sort_once(filename, use_merge);
    }

    for (int i = 1; i < 31; ++i) {
        double value = measurements[i];
        int j = i - 1;
        while (j >= 0 && measurements[j] > value) {
            measurements[j + 1] = measurements[j];
            --j;
        }
        measurements[j + 1] = value;
    }

    *q1_ms = measurements[7];
    *median_ms = measurements[15];
    *q3_ms = measurements[23];
}

int benchmark_one_file(BenchmarkResult *result, char *filename, int count)
{
    result->count = count;
    measure_sort(filename, 0, &result->insertion_ms,
                 &result->insertion_q1_ms, &result->insertion_q3_ms);
    measure_sort(filename, 1, &result->merge_ms,
                 &result->merge_q1_ms, &result->merge_q3_ms);
    return 1;
}

int run_benchmark(BenchmarkResult results[])
{
    FILE *output = fopen("benchmark_results.csv", "w");
    fprintf(output,
            "count,insertion_ms,insertion_q1_ms,insertion_q3_ms,"
            "merge_ms,merge_q1_ms,merge_q3_ms\n");

    int result_count = 0;

    for (int count = 1; count <= 100; ++count) {
        char filename[64];
        sprintf(filename, "test_data/%d.txt", count);
        result_count += benchmark_one_file(&results[result_count], filename, count);
    }

    result_count += benchmark_one_file(&results[result_count], "test_data/250.txt", 250);
    result_count += benchmark_one_file(&results[result_count], "test_data/500.txt", 500);
    result_count += benchmark_one_file(&results[result_count], "test_data/750.txt", 750);
    result_count += benchmark_one_file(&results[result_count], "test_data/1000.txt", 1000);
    result_count += benchmark_one_file(&results[result_count], "test_data/1250.txt", 1250);
    result_count += benchmark_one_file(&results[result_count], "test_data/1500.txt", 1500);
    result_count += benchmark_one_file(&results[result_count], "test_data/1750.txt", 1750);
    result_count += benchmark_one_file(&results[result_count], "test_data/2000.txt", 2000);

    for (int i = 0; i < result_count; ++i) {
        fprintf(output, "%d,%.9f,%.9f,%.9f,%.9f,%.9f,%.9f\n",
                results[i].count,
                results[i].insertion_ms,
                results[i].insertion_q1_ms,
                results[i].insertion_q3_ms,
                results[i].merge_ms,
                results[i].merge_q1_ms,
                results[i].merge_q3_ms);
    }

    fclose(output);
    system("python plot_benchmark.py");
    return result_count;
}
