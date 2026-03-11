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

    // 1. Tokenize
    Stack* infixStack = Tokenize(expression);

    // 2. Reverse (Shunting yard expects specific order or maybe implementation detail)
    // Based on main.c, we reverse the stack after tokenizing.
    infixStack = ReverseStack(infixStack);

    // 3. Convert to Postfix
    Stack* postfixStack = ShuntingYardAlgorithm(infixStack);

    // 4. Evaluate
    double result = EvaluatePostfix(postfixStack, x);

    // 5. Cleanup
    FreeStack(infixStack);
    FreeStack(postfixStack);

    return result;
}

// x+1  x + 1 x - variable x, operator +, number 1