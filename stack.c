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
    if (stack == NULL) {
        return NULL;
    }

    stack->top = NULL;
    stack->size = 0;
    return stack;
}

int stack_push(Stack *stack, int value)
{
    if (stack == NULL) {
        return 0;
    }

    StackNode *node = malloc(sizeof(*node));
    if (node == NULL) {
        return 0;
    }

    node->value = value;
    node->next = stack->top;
    stack->top = node;
    ++stack->size;
    return 1;
}

int stack_pop(Stack *stack, int *value)
{
    if (stack == NULL || value == NULL || stack->top == NULL) {
        return 0;
    }

    StackNode *node = stack->top;
    *value = node->value;
    stack->top = node->next;
    free(node);
    --stack->size;
    return 1;
}

int stack_peek(const Stack *stack, int *value)
{
    if (stack == NULL || value == NULL || stack->top == NULL) {
        return 0;
    }

    *value = stack->top->value;
    return 1;
}

int stack_is_empty(const Stack *stack)
{
    return stack == NULL || stack->top == NULL;
}

size_t stack_size(const Stack *stack)
{
    return stack == NULL ? 0 : stack->size;
}

int stack_move_top(Stack *source, Stack *destination)
{
    if (source == NULL || destination == NULL || source == destination || source->top == NULL) {
        return 0;
    }

    StackNode *node = source->top;
    source->top = node->next;
    node->next = destination->top;
    destination->top = node;
    --source->size;
    ++destination->size;
    return 1;
}

void stack_destroy(Stack *stack)
{
    if (stack == NULL) {
        return;
    }

    StackNode *node = stack->top;
    while (node != NULL) {
        StackNode *next = node->next;
        free(node);
        node = next;
    }

    free(stack);
}
