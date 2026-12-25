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
    Stack *stack = (Stack *)malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

void stack_push(Stack *stack, int value)
{
    StackNode *node = (StackNode *)malloc(sizeof(StackNode));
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

int stack_is_empty(Stack *stack)
{
    return stack->top == NULL;
}

void stack_destroy(Stack *stack)
{
    while (!stack_is_empty(stack)) {
        stack_pop(stack);
    }
}
