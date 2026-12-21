#include "fileio.h"
#include "sort.h"
#include "benchmark.h"

#include <stdio.h>
#include <string.h>

int run_interactive(void)
{
    int repeat = 1;

    while (repeat) {
        Stack *stack = stack_create();

        printf("Введите целые числа через пробел: ");
        while (!io_read_stack(stdin, stack)) {
            printf("Некорректный ввод. Введите целые числа через пробел: ");
        }

        Stack *merge_stack = stack_create();
        Stack *temporary = stack_create();
        while (!stack_is_empty(stack)) {
            stack_push(temporary, stack_pop(stack));
        }
        while (!stack_is_empty(temporary)) {
            int value = stack_pop(temporary);
            stack_push(stack, value);
            stack_push(merge_stack, value);
        }
        stack_destroy(temporary);

        io_save_original("result.txt", stack);

        printf("Сортировка вставками: ");
        stack_sort_insertion(stack);
        io_print_sorted(stdout, stack);
        io_append_sorted("result.txt", stack);

        printf("Сортировка слиянием: ");
        stack_sort_merge(merge_stack);
        io_print_sorted(stdout, merge_stack);
        io_append_sorted("result.txt", merge_stack);

        printf("Результат сохранён в result.txt.\n");
        stack_destroy(stack);
        stack_destroy(merge_stack);

        printf("Повторить? (y/n): ");
        int answer = getchar();
        while (answer != '\n') {
            int next = getchar();
            if (next == '\n') {
                break;
            }
        }
        repeat = answer == 'y' || answer == 'Y';
    }

    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--benchmark") == 0) {
        BenchmarkResult results[108];
        printf("Бенчмарк запущен, выполняются замеры...\n");
        int result_count = run_benchmark(results );
        for (int i = 0; i < result_count; ++i) {
            printf("%d чисел: вставки %.3f мс, слияние %.3f мс\n",
                   results[i].count, results[i].insertion_ms,
                   results[i].merge_ms);
        }
        printf("Результаты записаны в benchmark_results.csv\n");
        return 0;
    }

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        io_show_file(argv[2], stdout);
        return 0;
    }

    return run_interactive();
}
