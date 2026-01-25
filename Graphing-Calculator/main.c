#define _CRT_SECURE_NO_WARNINGS
#include "parser.h" // Assuming your ShuntingYard is declared here
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
void printStack(Stack* stack, const char* label);
char* removeWhitespace(char* str);

int main() {
    while (true) {
        char buffer[100];
        printf("Enter math expression (e.g., 3 + 4 * 2): ");

        if (fgets(buffer, sizeof(buffer), stdin)) {
            buffer[strcspn(buffer, "\n")] = 0;

            char* cleanedBuffer = removeWhitespace(buffer);

            // 1. Tokenize (Infix)
            Stack* infixStack = Tokenize(cleanedBuffer);

            // 2. IMPORTANT: Reverse the Tokenizer stack
            // Tokenizer puts the LAST token at the top. Parser needs the FIRST at the top.
            infixStack = ReverseStack(infixStack);
            printStack(infixStack, "INFIX (Ready for Parser)");

            // 3. Parse (Shunting Yard)
            Stack* postfixStack = ShuntingYardAlgorithm(infixStack);

            // 4. Reverse the output
            // Shunting yard builds the stack 'backwards', reverse it for the evaluator
            //postfixStack = ReverseStack(postfixStack);
            printStack(postfixStack, "POSTFIX (Final RPN)");

            // Cleanup (Note: ShuntingYardAlgorithm should have freed the temporary operator stack)
            // We can free postfixStack at the very end of the program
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

// ... your removeWhitespace remains the same ...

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
