#include "stack.h"

#include <stdlib.h>

typedef struct StackNode {
    int value;
    struct StackNode *next;
} StackNode;

struct Stack {
    StackNode *top;
    size_t size;
};

Stack *stack_create(void)
{
    Stack *stack = malloc(sizeof(*stack));
    stack->top = NULL;
    stack->size = 0;
    return stack;
}

void stack_push(Stack *stack, int value)
{
    StackNode *node = malloc(sizeof(*node));
    node->value = value;
    node->next = stack->top;
    stack->top = node;
    ++stack->size;
}

int stack_pop(Stack *stack)
{
    StackNode *node = stack->top;
    int value = node->value;
    stack->top = node->next;
    free(node);
    --stack->size;
    return value;
}

int stack_peek(const Stack *stack)
{
    return stack->top->value;
}

int stack_is_empty(const Stack *stack)
{
    return stack->top == NULL;
}

size_t stack_size(const Stack *stack)
{
    return stack->size;
}

void stack_move_top(Stack *source, Stack *destination)
{
    StackNode *node = source->top;
    source->top = node->next;
    node->next = destination->top;
    destination->top = node;
    --source->size;
    ++destination->size;
}

void stack_destroy(Stack *stack)
{
    StackNode *node = stack->top;
    while (node != NULL) {
        StackNode *next = node->next;
        free(node);
        node = next;
    }

    free(stack);
}
