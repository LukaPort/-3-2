#include "fileio.h"

#include <ctype.h>
#include <limits.h>
#include<stdlib.h>

void io_move_all(Stack *source, Stack *destination)
{
    while (!stack_is_empty(source)) {
        stack_push(destination, stack_pop(source));
    }
}

int io_read_stack(FILE *input, Stack *stack)
{
    int sign = 1;
    long long value = 0;
    int reading = 0;
    int digits = 0;
    int count = 0;
    int valid = 1;
    int ch;

    while ((ch = fgetc(input)) != EOF && ch != '\n') {
        if (isspace(ch)) {
            if (reading) {
                if (digits == 0) {
                    valid = 0;
                } else if (valid) {
                    stack_push(stack, (int)(sign * value));
                    ++count;
                }
                sign = 1;
                value = 0;
                reading = 0;
                digits = 0;
            }
        } else if (ch == '-' || ch == '+') {
            if (reading) {
                valid = 0;
            } else {
                sign = ch == '-' ? -1 : 1;
                reading = 1;
            }
        } else if (ch >= '0' && ch <= '9') {
            char str[2]={(char)ch, '\0'};
            int digit = (int)strtol(str,NULL,10);
            long long limit = sign < 0 ? (long long)INT_MAX + 1 : INT_MAX;
            reading = 1;
            if (value > (limit - digit) / 10) {
                valid = 0;
            } else if (valid) {
                value = value * 10 + digit;
            }
            ++digits;
        } else {
            valid = 0;
        }
    }

    if (reading) {
        if (digits == 0) {
            valid = 0;
        } else if (valid) {
            stack_push(stack, (int)(sign * value));
            ++count;
        }
    }

    if (!valid || count == 0) {
        while (!stack_is_empty(stack)) {
            stack_pop(stack);
        }
        return 0;
    }

    return 1;
}

void io_save_original(char *filename, Stack *stack)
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

void io_append_sorted(char *filename, Stack *stack)
{
    FILE *file = fopen(filename, "a");

    write_sorted(file, stack, 1);
    fclose(file);
}

void io_print_sorted(FILE *output, Stack *stack)
{
    write_sorted(output, stack, 0);
}

void io_show_file(char *filename, FILE *output)
{
    FILE *file = fopen(filename, "r");

    int ch;
    while ((ch = fgetc(file)) != EOF) {
        fputc(ch, output);
    }

    fclose(file);
}
