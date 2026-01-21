#pragma once 

#include <stdbool.h>
#include "tokens.h" 


typedef struct Stack { 
	Token* items; 
	int top; 
	int capacity;
} Stack; 

Stack* initStack(int capacity);
bool isEmpty(Stack* stack);
void push(Stack* stack, Token item); 
void pop(Stack* stack); 
Token* peek(Stack* stack);