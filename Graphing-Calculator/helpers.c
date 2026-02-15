#include "helpers.h"

void printStack(Stack* stack, const char* label) {
    if (stack->top == -1) {
        printf("%s: Stack is empty.\n", label);
        return;
    }

    printf("\n--- %s ---\n", label);
    // We print from 0 to top-1 to see the sequence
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