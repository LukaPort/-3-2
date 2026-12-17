#include "sort.h"
#include "stack.h"

void sort_move_all(Stack *source, Stack *destination)
{
    while (!stack_is_empty(source)) {
        stack_push(destination, stack_pop(source));
    }
}

void merge_sorted_stacks(Stack *left, Stack *right, Stack *merged)
{
    while (!stack_is_empty(left) && !stack_is_empty(right)) {
        int left_value = stack_pop(left);
        int right_value = stack_pop(right);

        if (left_value <= right_value) {
            stack_push(right, right_value);
            stack_push(merged, left_value);
        } else {
            stack_push(left, left_value);
            stack_push(merged, right_value);
        }
    }

    sort_move_all(left, merged);
    sort_move_all(right, merged);
}

void stack_sort_insertion(Stack *stack)
{
    Stack *ordered = stack_create();
    Stack *holding = stack_create();
    while (!stack_is_empty(stack)) {
        int candidate_value = stack_pop(stack);

        while (!stack_is_empty(ordered)) {
            int ordered_value = stack_pop(ordered);
            if (ordered_value <= candidate_value) {
                stack_push(ordered, ordered_value);
                break;
            }
            stack_push(holding, ordered_value);
        }

        stack_push(ordered, candidate_value);
        sort_move_all(holding, ordered);
    }

    sort_move_all(ordered, stack);

    stack_destroy(ordered);
    stack_destroy(holding);
}

void stack_sort_merge(Stack *stack)
{
    Stack *left = stack_create();
    Stack *right = stack_create();
    Stack *merged = stack_create();
    int take_left = 1;

    while (!stack_is_empty(stack)) {
        int value = stack_pop(stack);
        if (take_left) {
            stack_push(left, value);
        } else {
            stack_push(right, value);
        }
        take_left = !take_left;
    } 

    if (stack_is_empty(left) || stack_is_empty(right)) {
        sort_move_all(left, stack);
        sort_move_all(right, stack);
        stack_destroy(left);
        stack_destroy(right);
        stack_destroy(merged);
        return;
    }

    stack_sort_merge(left);
    stack_sort_merge(right);
    merge_sorted_stacks(left, right, merged);
    sort_move_all(merged, stack);

    stack_destroy(left);
    stack_destroy(right);
    stack_destroy(merged);
}

