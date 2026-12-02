#include <stdio.h>
#include "stack.h"

void io_read_stack(FILE *input, Stack *stack);
void io_save_original(const char *filename, Stack *stack);
void io_append_sorted(const char *filename, Stack *stack);
void io_print_sorted(FILE *output, Stack *stack);
void io_show_file(const char *filename, FILE *output);
