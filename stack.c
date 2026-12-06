#include "stack.h"

#include <stdlib.h>

typedef struct StackNode {
    int value;
    struct StackNode *next;
} StackNode;

struct Stack {
    StackNode *top;
};

Stack *stack_create(void)
{
    Stack *stack = malloc(sizeof(*stack));
    stack->top = NULL;
    return stack;
}

void stack_push(Stack *stack, int value)
{
    StackNode *node = malloc(sizeof(*node));
    node->value = value;
    node->next = stack->top;
    stack->top = node;
}

int stack_pop(Stack *stack)
{
    StackNode *node = stack->top;
    int value = node->value;
    stack->top = node->next;
    free(node);
    return value;
}

int stack_is_empty(const Stack *stack)
{
    return stack->top == NULL;
}

size_t stack_size(const Stack *stack)
{
    size_t size = 0;
    StackNode *node = stack->top;
    while (node != NULL) {
        ++size;
        node = node->next;
    }
    return size;
}

void stack_destroy(Stack *stack)
{
    while (!stack_is_empty(stack)) {
        stack_pop(stack);
    }
    free(stack);
}
