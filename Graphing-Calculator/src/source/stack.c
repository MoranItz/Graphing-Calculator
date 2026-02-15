#include "stack.h"


// This function initializes a stack with a given capacity
// and returns a pointer to the stack.
// Input: capacity - the maximum number of items the stack can hold
// Output: pointer to the initialized stack
Stack* InitializeStack() {
	// Allocate memory for the stack structure
	Stack* stack = (Stack*)malloc(sizeof(Stack));
	if (stack == NULL) {
		fprintf(stderr, "Memory allocation failed during stack initialization.\n");
		exit(EXIT_FAILURE);
	}

	// Initialize stack properties
	stack->capacity = STACK_INITIAL_CAPACITY;
	stack->top = -1;
	stack->items = (Token*)malloc(sizeof(Token) * STACK_INITIAL_CAPACITY);
	return stack;

}

// This function checks if the stack is empty.
// Input: stack - pointer to the stack
// Output: true if the stack is empty, false otherwise
bool IsEmpty(Stack* stack)
{
	return stack->top == -1;

}

// This function pushes an item onto the stack.
// Input: stack - pointer to the stack
// 	  item - the item to be pushed onto the stack
void Push(Stack* stack, Token item)
{
	// Check if the stack is full and resize if necessary
	if (stack->capacity == stack->top + NEXT_STACK_ITEM) {
		// Double the stack capacity
		Token* items = realloc(stack->items, sizeof(Token) * stack->capacity * 2);
		if (items == NULL) {
			fprintf(stderr, "Memory allocation failed during push operation.\n");
			exit(EXIT_FAILURE);
		}
		stack->items = items;
		stack->capacity *= 2;
	}
	// Increment the top index and add the new item
	stack->items[stack->top + NEXT_STACK_ITEM] = item;
	stack->top++;

}

// This function pops an item from the stack and returns it.
// Input: stack - pointer to the stack
// Output: the item popped from the stack
Token Pop(Stack* stack)
{
	if (stack->top == -1) {
		fprintf(stderr, "Stack underflow on pop operation.\n");
		exit(EXIT_FAILURE);
	}
	// Decrement the top index and return the top item
	stack->top--;
	return stack->items[stack->top + NEXT_STACK_ITEM];

}

// This function returns the top item of the stack without removing it.
// Input: stack - pointer to the stack
// Output: the top item of the stack
Token Peek(Stack* stack)
{
	if (stack->top == -1) {
		fprintf(stderr, "Stack underflow on peek operation.\n");
		exit(EXIT_FAILURE);
	}
	return stack->items[stack->top];

}


// This function frees the memory allocated for the stack.
// Input: stack - pointer to the stack to be freed
void FreeStack(Stack* stack)
{
	if (stack == NULL) {
		return;
	}
	if (stack->items != NULL) {
		free(stack->items);
	}
	free(stack);
}
