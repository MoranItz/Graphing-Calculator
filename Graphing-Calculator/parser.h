#pragma once

#include "tokenizer.h"

Stack* ShuntingYardAlgorithm(Stack* stack);
Stack* ReverseStack(Stack* stack);
int GetPrecedence(char operat);
bool IsRightAssociative(char operat);
