#include "stack.h"
#include <stdlib.h>

stack_Stack *stack_create_stack(size_t initial_capacity)
{
	if (initial_capacity == 0) return NULL;
	stack_Stack *stack = malloc(sizeof(stack_Stack));
	if (stack == NULL) return NULL;
	stack->capacity = initial_capacity;
	stack->values = malloc(stack->capacity * sizeof(int));
	if (stack->values == NULL)
	{
		free(stack);
		return NULL;
	}
	stack->size = 0;
	return stack;
}

void stack_clear_stack(stack_Stack *stack)
{
	if (stack == NULL) return;
	stack->size = 0;
}

void stack_free_stack(stack_Stack *stack)
{
	if (stack == NULL) return;
	free(stack->values);
	free(stack);
}

stack_Status stack_push(stack_Stack *stack, int value)
{
	if (stack == NULL) return stack_ERR_NULL;
	if (stack->size == stack->capacity)
	{
		size_t new_capacity = stack->capacity * 2;
		int *temp = realloc(stack->values, new_capacity * sizeof(int));
		if (temp == NULL) return stack_ERR_ALLOC;
		stack->values = temp;
		stack->capacity = new_capacity;
	}
	stack->values[stack->size] = value;
	stack->size++;
	return stack_OK;
}

stack_Status stack_pop(stack_Stack *stack, int *out_value)
{
	if (stack == NULL) return stack_ERR_NULL;
	if (out_value == NULL) return stack_ERR_NULL;
	if (stack->size == 0) return stack_ERR_EMPTY;
	*out_value = stack->values[stack->size - 1];
	stack->size--;
	return stack_OK;
}

stack_Status stack_top(stack_Stack *stack, int *out_value)
{
	if (stack == NULL) return stack_ERR_NULL;
	if (out_value == NULL) return stack_ERR_NULL;
	if (stack->size == 0) return stack_ERR_EMPTY;
	*out_value = stack->values[stack->size - 1];
	return stack_OK;
}

size_t stack_size(stack_Stack *stack)
{
	if (stack == NULL) return 0;
	return stack->size;
}

bool stack_is_empty(stack_Stack *stack)
{
	if (stack == NULL) return true;
	if (stack->size == 0) return true;
	return false;
}
