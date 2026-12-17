typedef struct Stack Stack;

Stack *stack_create(void);
void stack_push(Stack *stack, int value);
int stack_pop(Stack *stack);
int stack_is_empty(Stack *stack);
void stack_destroy(Stack *stack);

