#include "fileio.h"
#include "sort.h"

#include <stdio.h>
#include <string.h>

int run_interactive(void)
{
    const char *result_filename = "result.txt";
    int repeat = 1;

    while (repeat) {
        Stack *stack = stack_create();

        printf("Введите целые числа через пробел: ");
        io_read_stack(stdin, stack);

        io_save_original(result_filename, stack);

        stack_sort_insertion(stack);

        printf("Отсортированный ряд: ");
        io_print_sorted(stdout, stack);
        io_append_sorted(result_filename, stack);

        printf("Результат сохранён в %s.\n", result_filename);
        stack_destroy(stack);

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
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        io_show_file(argv[2], stdout);
        return 0;
    }

    return run_interactive();
}
