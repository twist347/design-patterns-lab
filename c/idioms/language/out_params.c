#include <stdio.h>
#include <stddef.h>

typedef struct {
    int data[16];
    size_t size;
} Stack;

bool stack_pop(Stack *stack, int *out_val) {
    if (stack->size == 0) {
        return false;
    }

    --stack->size;
    *out_val = stack->data[stack->size];

    return true;
}

void demo_out_param() {
    Stack stack = {.data = {10, 20, 30}, .size = 3};

    int val;

    while (stack_pop(&stack, &val)) {
        printf("%d\n", val);
    }
}

int main() {
    demo_out_param();
}
