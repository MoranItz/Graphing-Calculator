#define _CRT_SECURE_NO_WARNINGS

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "evaluator.h"

void printStack(Stack* stack, const char* label);
char* removeWhitespace(char* str);

int main() {
    char buffer[100];

    while (1) {
        printf("\n------------------------------------------\n");
        printf("Enter math expression (or 'exit' to quit): ");

        if (fgets(buffer, sizeof(buffer), stdin)) {
            buffer[strcspn(buffer, "\n")] = 0;

            if (strcmp(buffer, "exit") == 0) break;
            if (strlen(buffer) == 0) continue;

            Stack* infixStack = Tokenize(buffer);

            infixStack = ReverseStack(infixStack);
            printStack(infixStack, "INFIX (Ready for Parser)");

            Stack* postfixStack = ShuntingYardAlgorithm(infixStack);

            printStack(postfixStack, "POSTFIX (Final RPN)");

            double xValue = 0.0;
            if (strstr(buffer, "x") != NULL) {
                printf("Enter value for x: ");
                scanf("%lf", &xValue);
                getchar();
            }

            double result = EvaluatePostfix(postfixStack, xValue);
            printf("\n>>> RESULT: %.4f\n", result);

            FreeStack(infixStack);
            FreeStack(postfixStack);
        }
    }

    return 0;
}

void printStack(Stack* stack, const char* label) {
    if (stack->top == -1) {
        printf("%s: Stack is empty.\n", label);
        return;
    }

    printf("\n--- %s ---\n", label);
    for (int i = 0; i < stack->top + 1; i++) {
        Token t = stack->items[i];
        switch (t.type) {
        case TOKEN_NUMBER:   printf("[%d] NUMBER: %g\n", i, t.numberValue); break;
        case TOKEN_OPERATOR: printf("[%d] OPERATOR: %c\n", i, t.operatorValue); break;
        case TOKEN_VARIABLE: printf("[%d] VARIABLE: %c\n", i, t.variableName); break;
        case TOKEN_FUNCTION: printf("[%d] FUNCTION: %s\n", i, t.functionName); break;
        case TOKEN_LPAREN:   printf("[%d] LPAREN\n", i); break;
        case TOKEN_RPAREN:   printf("[%d] RPAREN\n", i); break;
        }
    }
    printf("------------------------------------------\n");
}

char* removeWhitespace(char* str) {
    int i = 0, j = 0;
    while (str[i]) {
        if (str[i] != ' ' && str[i] != '\t') {
            str[j++] = str[i];
        }
        i++;
    }
    str[j] = '\0';
    return str;
}
