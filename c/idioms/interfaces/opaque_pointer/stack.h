#pragma once

typedef struct Stack Stack;

Stack *stack_create();
void stack_destroy(Stack *stack);

bool stack_push(Stack *stack, int val);
bool stack_pop(Stack *stack, int *out_val);
