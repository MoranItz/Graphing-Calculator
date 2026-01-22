#pragma once

#include "tokenizer.h"

Stack* ShuntingYardAlgorithm(Stack* stack);
Stack* ReverseStack(Stack* stack);
int GetPrecedence(Token token);
bool IsRightAssociative(Token token);
