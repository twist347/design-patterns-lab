#include "stack.h"

#include <stdlib.h>

constexpr size_t STACK_CAPACITY = 16;

struct Stack {
    int data[STACK_CAPACITY];
    size_t size;
};

Stack *stack_create() {
    Stack *stack = calloc(1, sizeof *stack);
    return stack;
}

void stack_destroy(Stack *stack) {
    free(stack);
}

bool stack_push(Stack *stack, int val) {
    if (stack->size == STACK_CAPACITY) {
        return false;
    }

    stack->data[stack->size] = val;
    ++stack->size;
    return true;
}

bool stack_pop(Stack *stack, int *out_val) {
    if (stack->size == 0) {
        return false;
    }

    --stack->size;
    *out_val = stack->data[stack->size];
    return true;
}
