#define _CRT_SECURE_NO_WARNINGS
#include "tokenizer.h"
#include "parser.h"
#include "evaluator.h"
#include "stack.h"
#include <stdlib.h>

__declspec(dllexport) double Calculate(const char* expression, double x) {
    if (expression == NULL || *expression == '\0') {
        return 0.0;
    }
    Stack* infixStack = Tokenize(expression);
    infixStack = ReverseStack(infixStack);

    Stack* postfixStack = ShuntingYardAlgorithm(infixStack);
    double result = EvaluatePostfix(postfixStack, x);

    FreeStack(infixStack);
    FreeStack(postfixStack);

    return result;
}

// x+1  x + 1 x - variable x, operator +, number 1