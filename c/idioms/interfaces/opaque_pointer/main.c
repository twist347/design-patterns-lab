#include "stack.h"

#include <stdio.h>
#include <stdlib.h>

int main() {
    Stack *stack = stack_create();
    if (stack == nullptr) {
        return EXIT_FAILURE;
    }

    if (!stack_push(stack, 10) || !stack_push(stack, 20)) {
        stack_destroy(stack);
        return EXIT_FAILURE;
    }

    int val;
    while (stack_pop(stack, &val)) {
        printf("%d\n", val);
    }

    stack_destroy(stack);
}
