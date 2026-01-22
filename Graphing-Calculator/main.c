#define _CRT_SECURE_NO_WARNINGS
#include "tokenizer.h"
#include <string.h>

Token createToken(TokenType type, double numberValue, char operatorValue, char variableName, char* functionName);
void printStack(Stack* stack);
char* removeWhitespace(char* str);


int main() {
    char buffer[100];
    printf("Enter expression: ");
    
    if (fgets(buffer, sizeof(buffer), stdin)) {
        buffer[strcspn(buffer, "\n")] = 0;

        char* cleanedBuffer = removeWhitespace(buffer);
        Stack* stack = Tokenize(cleanedBuffer);
        printStack(stack);
    }

    return 0;
}



Token createToken(TokenType type, double numberValue, char operatorValue, char variableName, char* functionName) {
    Token token;
    token.type = type;
    switch (type) {
        case TOKEN_NUMBER:
            token.numberValue = numberValue;
            break;
        case TOKEN_OPERATOR:
            token.operatorValue = operatorValue;
            break;
        case TOKEN_VARIABLE:
            token.variableName = variableName;
            break;
        case TOKEN_FUNCTION:
            token.functionName = functionName;
            break;
        default:
            break;
    }
    return token;
}

void printStack(Stack* stack) {
    if (stack->top == -1) {
        printf("Stack is empty.\n");
        return;
    }

    printf("--- STACK DEBUG (Top: %d, Capacity: %d) ---\n", stack->top, stack->capacity);

    for (int i = 0; i <= stack->top; i++) {
        printf("[%d] ", i);

        // Switch based on the type of token
        switch (stack->items[i].type) {
        case TOKEN_NUMBER:
            printf("NUMBER: %g\n", stack->items[i].numberValue);
            break;
        case TOKEN_OPERATOR:
            printf("OPERATOR: %c\n", stack->items[i].operatorValue);
            break;
        case TOKEN_VARIABLE:
            printf("VARIABLE: %c\n", stack->items[i].variableName);
            break;
        case TOKEN_FUNCTION:
            printf("FUNCTION: %s\n", stack->items[i].functionName);
            break;
        case TOKEN_LPAREN:
            printf("LEFT PARENTASES: %c\n", stack->items[i].lprnChar);
            break;
        case TOKEN_RPAREN:
            printf("RIGHT PARENTASES: %c\n", stack->items[i].rprnChar);
            break;
        default:
            printf("UNKNOWN TYPE\n");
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
