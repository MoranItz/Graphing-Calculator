#include <stdio.h>
#include <stdlib.h>

#include "stack.h"


// This function initializes a stack with a given capacity
// and returns a pointer to the stack.
// Input: capacity - the maximum number of items the stack can hold
// Output: pointer to the initialized stack
Stack* initStack(int capacity) {
	// Allocate memory for the stack structure
	Stack* stack = (Stack*)malloc(sizeof(Stack) * capacity);
	if (stack == NULL) {
		return NULL;
	}
	// Initialize stack properties
	stack->capacity = capacity;
	stack->top = -1;
	stack->items = (Token*)malloc(sizeof(Token) * capacity);
	return stack;
}