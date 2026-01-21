#pragma once 

#include <stdbool.h>
#include "tokens.h" 

#define NEXT_STACK_ITEM 1

typedef struct Stack { 
	Token* items; 
	int top; 
	int capacity;
} Stack; 

Stack* InitializeStack(int capacity);
bool IsEmpty(Stack* stack);
void Push(Stack* stack, Token item); 
Token Pop(Stack* stack); 
Token Peek(Stack* stack);