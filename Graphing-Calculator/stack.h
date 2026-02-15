#pragma once 

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "tokens.h" 

#define NEXT_STACK_ITEM 1
#define STACK_INITIAL_CAPACITY 10

typedef struct Stack { 
	Token* items; 
	int top; 
	int capacity;
} Stack; 

Stack* InitializeStack();
bool IsEmpty(Stack* stack);
void Push(Stack* stack, Token item); 
Token Pop(Stack* stack); 
Token Peek(Stack* stack);
void FreeStack(Stack* stack);
