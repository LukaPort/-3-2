#include "fileio.h"

#include <ctype.h>

void io_move_all(Stack *source, Stack *destination)
{
    while (!stack_is_empty(source)) {
        stack_push(destination, stack_pop(source));
    }
}

void io_read_stack(FILE *input, Stack *stack)
{
    int sign = 1;
    int value = 0;
    int reading = 0;
    int ch;

    while ((ch = fgetc(input)) != EOF && ch != '\n') {
        if (isspace((unsigned char)ch)) {
            if (reading) {
                stack_push(stack, sign * value);
                sign = 1;
                value = 0;
                reading = 0;
            }
        } else if (!reading && (ch == '-' || ch == '+')) {
            sign = ch == '-' ? -1 : 1;
            reading = 1;
        } else {
            value = value * 10 + ch - '0';
            reading = 1;
        }
    }

    if (reading) {
        stack_push(stack, sign * value);
    }
}

void io_save_original(const char *filename, Stack *stack)
{
    FILE *file = fopen(filename, "w");

    Stack *first = stack_create();
    Stack *second = stack_create();

    fprintf(file, "original: ");
    io_move_all(stack, first);

    while (!stack_is_empty(first)) {
        int value = stack_pop(first);
        fprintf(file, "%d ", value);
        stack_push(second, value);
    }
    fputc('\n', file);

    io_move_all(second, stack);
    io_move_all(first, stack);
    stack_destroy(first);
    stack_destroy(second);

    fclose(file);
}

void write_sorted(FILE *output, Stack *stack, int include_label)
{
    Stack *temporary = stack_create();

    if (include_label) {
        fprintf(output, "sorted: ");
    }

    while (!stack_is_empty(stack)) {
        int value = stack_pop(stack);
        fprintf(output, "%d ", value);
        stack_push(temporary, value);
    }
    fputc('\n', output);

    io_move_all(temporary, stack);
    stack_destroy(temporary);
}

void io_append_sorted(const char *filename, Stack *stack)
{
    FILE *file = fopen(filename, "a");

    write_sorted(file, stack, 1);
    fclose(file);
}

void io_print_sorted(FILE *output, Stack *stack)
{
    write_sorted(output, stack, 0);
}

void io_show_file(const char *filename, FILE *output)
{
    FILE *file = fopen(filename, "r");

    int ch;
    while ((ch = fgetc(file)) != EOF) {
        fputc(ch, output);
    }

    fclose(file);
}
