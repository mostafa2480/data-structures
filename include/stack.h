#ifndef STACK_H
#define STACK_H

#include <stddef.h>
#include <stdbool.h>

typedef enum
{
	stack_OK = 0,
	stack_ERR_NULL,
	stack_ERR_EMPTY,
	stack_ERR_ALLOC
} stack_Status;

typedef struct
{
	int *values;
	size_t size;
	size_t capacity;

} stack_Stack;

stack_Stack *stack_create_stack(size_t initial_capacity);
void stack_clear_stack(stack_Stack *stack);
void stack_free_stack(stack_Stack *stack);
stack_Status stack_push(stack_Stack *stack, int value);
stack_Status stack_pop(stack_Stack *stack, int *out_value);
stack_Status stack_top(stack_Stack *stack, int *out_value);
size_t stack_size(stack_Stack *stack);
bool stack_is_empty(stack_Stack *stack);

#endif
