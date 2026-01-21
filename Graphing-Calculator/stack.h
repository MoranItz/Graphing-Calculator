#pragma once 
#include "tokens.h" 

struct Stack { 
	Token* items; 
	int top; 
	int capacity;
}; 


Stack* initStack(int capacity);
bool isEmpty(Stack* stack);
void push(Stack* stack, Token item); 
void pop(Stack* stack); 
Token* peek(Stack* stack);