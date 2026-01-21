#pragma once

#include <ctype.h>
#include <string.h>
#include "stack.h"
#include "constants.h"

#define TEMP_BUFFER_SIZE 32



Stack* Tokenize(const char* expression);
bool IsToken();
bool IsDigit(char value);
bool IsLetter(char value);
bool IsFunction(const char* expression);
int GetFunctionIndex(const char* function);
double GetConstantValue(const char* constantName);
Token ReadNumber(const char** expressionPointer);
Token ReadOperator(const char** expressionPointer);
Token ReadWord(const char** expressionPointer);
