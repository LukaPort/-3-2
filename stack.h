#include <stddef.h>

typedef struct Stack Stack;

Stack *stack_create(void);
int stack_push(Stack *stack, int value);
int stack_pop(Stack *stack, int *value);
int stack_peek(const Stack *stack, int *value);
int stack_is_empty(const Stack *stack);
size_t stack_size(const Stack *stack);
int stack_move_top(Stack *source, Stack *destination);
void stack_destroy(Stack *stack);

