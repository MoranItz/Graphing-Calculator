#pragma once

#include "tokenizer.h"

Stack* ShuntingYardAlgorithm(Stack* stack);
void HandlePrecedenceOperators(Stack* operatorStack, Stack* outputStack, Token current);
void HandleParenthasisInSya(Stack* operatorStack, Stack* outputStack);
Stack* ReverseStack(Stack* stack);
int GetPrecedence(Token token);
bool IsRightAssociative(Token token);
