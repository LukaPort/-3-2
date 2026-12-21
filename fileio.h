#include <stdio.h>
#include "stack.h"

int io_read_stack(FILE *input, Stack *stack);
void io_save_original(char *filename, Stack *stack);
void io_append_sorted(char *filename, Stack *stack);
void io_print_sorted(FILE *output, Stack *stack);
void io_show_file(char *filename, FILE *output);
