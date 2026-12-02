#include "sort.h"
#include "stack.h"

void sort_move_all(Stack *source, Stack *destination)
{
    while (!stack_is_empty(source)) {
        stack_move_top(source, destination);
    }
}

void merge_sorted_stacks(Stack *left, Stack *right, Stack *merged)
{
    while (!stack_is_empty(left) && !stack_is_empty(right)) {
        if (stack_peek(left) <= stack_peek(right)) {
            stack_move_top(left, merged);
        } else {
            stack_move_top(right, merged);
        }
    }

    sort_move_all(left, merged);
    sort_move_all(right, merged);
}

void stack_sort_insertion(Stack *stack)
{
    Stack *ordered = stack_create();
    Stack *holding = stack_create();
    Stack *candidate = stack_create();

    while (!stack_is_empty(stack)) {
        stack_move_top(stack, candidate);
        int candidate_value = stack_peek(candidate);

        while (!stack_is_empty(ordered) && stack_peek(ordered) > candidate_value) {
            stack_move_top(ordered, holding);
        }

        stack_move_top(candidate, ordered);
        sort_move_all(holding, ordered);
    }

    sort_move_all(ordered, stack);

    stack_destroy(ordered);
    stack_destroy(holding);
    stack_destroy(candidate);
}

void stack_sort_merge_recursive(Stack *stack)
{
    size_t count = stack_size(stack);
    if (count < 2) {
        return;
    }

    Stack *left = stack_create();
    Stack *merged = stack_create();
    size_t left_count = count / 2;

    while (left_count > 0) {
        stack_move_top(stack, left);
        --left_count;
    }

    stack_sort_merge_recursive(left);
    stack_sort_merge_recursive(stack);
    merge_sorted_stacks(left, stack, merged);
    sort_move_all(merged, stack);

    stack_destroy(left);
    stack_destroy(merged);
}

void stack_sort_merge(Stack *stack)
{
    stack_sort_merge_recursive(stack);
}
