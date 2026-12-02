#include "sort.h"
#include "stack.h"

int sort_move_all(Stack *source, Stack *destination)
{
    while (!stack_is_empty(source)) {
        if (!stack_move_top(source, destination)) {
            return 0;
        }
    }

    return 1;
}

int merge_sorted_stacks(Stack *left, Stack *right, Stack *merged)
{
    if (left == NULL || right == NULL || merged == NULL || !stack_is_empty(merged)) {
        return 0;
    }

    while (!stack_is_empty(left) && !stack_is_empty(right)) {
        int left_value;
        int right_value;

        if (!stack_peek(left, &left_value) || !stack_peek(right, &right_value)) {
            return 0;
        }

        if (left_value <= right_value) {
            if (!stack_move_top(left, merged)) {
                return 0;
            }
        } else if (!stack_move_top(right, merged)) {
            return 0;
        }
    }

    return sort_move_all(left, merged) && sort_move_all(right, merged);
}

int stack_sort_insertion(Stack *stack)
{
    if (stack == NULL) {
        return 0;
    }

    Stack *ordered = stack_create();
    Stack *holding = stack_create();
    Stack *candidate = stack_create();

    if (ordered == NULL || holding == NULL || candidate == NULL) {
        stack_destroy(ordered);
        stack_destroy(holding);
        stack_destroy(candidate);
        return 0;
    }

    int success = 1;

    while (!stack_is_empty(stack)) {
        if (!stack_move_top(stack, candidate)) {
            success = 0;
            break;
        }

        int candidate_value;
        if (!stack_peek(candidate, &candidate_value)) {
            success = 0;
            break;
        }

        while (!stack_is_empty(ordered)) {
            int ordered_value;
            if (!stack_peek(ordered, &ordered_value)) {
                success = 0;
                break;
            }

            if (ordered_value <= candidate_value) {
                break;
            }

            if (!stack_move_top(ordered, holding)) {
                success = 0;
                break;
            }
        }

        if (!success) {
            break;
        }

        if (!stack_move_top(candidate, ordered) || !sort_move_all(holding, ordered)) {
            success = 0;
            break;
        }
    }

    if (success && !sort_move_all(ordered, stack)) {
        success = 0;
    }

    if (!success) {
        sort_move_all(candidate, stack);
        sort_move_all(holding, stack);
        sort_move_all(ordered, stack);
    }

    stack_destroy(ordered);
    stack_destroy(holding);
    stack_destroy(candidate);
    return success;
}

int stack_sort_merge_recursive(Stack *stack)
{
    if (stack == NULL) {
        return 0;
    }

    size_t count = stack_size(stack);
    if (count < 2) {
        return 1;
    }

    Stack *left = stack_create();
    Stack *merged = stack_create();

    if (left == NULL || merged == NULL) {
        stack_destroy(left);
        stack_destroy(merged);
        return 0;
    }

    size_t left_count = count / 2;
    while (left_count > 0) {
        if (!stack_move_top(stack, left)) {
            sort_move_all(left, stack);
            stack_destroy(left);
            stack_destroy(merged);
            return 0;
        }
        --left_count;
    }

    if (!stack_sort_merge_recursive(left) || !stack_sort_merge_recursive(stack)) {
        sort_move_all(left, stack);
        stack_destroy(left);
        stack_destroy(merged);
        return 0;
    }

    if (!merge_sorted_stacks(left, stack, merged)) {
        sort_move_all(left, stack);
        sort_move_all(merged, stack);
        stack_destroy(left);
        stack_destroy(merged);
        return 0;
    }

    if (!sort_move_all(merged, stack)) {
        sort_move_all(merged, stack);
        stack_destroy(left);
        stack_destroy(merged);
        return 0;
    }

    stack_destroy(left);
    stack_destroy(merged);
    return 1;
}

int stack_sort_merge(Stack *stack)
{
    return stack_sort_merge_recursive(stack);
}
