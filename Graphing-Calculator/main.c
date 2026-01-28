//#define _CRT_SECURE_NO_WARNINGS
//
//#include <string.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include "evaluator.h" // Assuming your ShuntingYard is declared here
//
//// Function prototypes
//void printStack(Stack* stack, const char* label);
//char* removeWhitespace(char* str);
//
//int main() {
//    char buffer[100];
//
//    while (1) {
//        printf("\n------------------------------------------\n");
//        printf("Enter math expression (or 'exit' to quit): ");
//
//        if (fgets(buffer, sizeof(buffer), stdin)) {
//            // Remove newline character
//            buffer[strcspn(buffer, "\n")] = 0;
//
//            // Exit condition
//            if (strcmp(buffer, "exit") == 0) break;
//            if (strlen(buffer) == 0) continue;
//
//            // 1. Tokenize (Infix)
//            // Note: If your Tokenize function doesn't handle whitespace, 
//            // use your removeWhitespace helper here.
//            Stack* infixStack = Tokenize(buffer);
//
//            // 2. Reverse the Tokenizer stack
//            // We do this because the Tokenizer pushes 1, then 2, then 3.
//            // But the Parser wants to "Pop" 1 first.
//            infixStack = ReverseStack(infixStack);
//            printStack(infixStack, "INFIX (Ready for Parser)");
//
//            // 3. Parse (Shunting Yard)
//            Stack* postfixStack = ShuntingYardAlgorithm(infixStack);
//
//            // Note: Depending on your SYA implementation, you might not need to reverse.
//            // If your SYA pushes tokens so the first operand is at index 0, 
//            // the EvaluatePostfix loop (i=0 to top) will work perfectly.
//            printStack(postfixStack, "POSTFIX (Final RPN)");
//
//            // 4. Evaluate
//            double xValue = 0.0;
//            // Check if 'x' is in the expression (optional, but good for testing)
//            if (strstr(buffer, "x") != NULL) {
//                printf("Enter value for x: ");
//                scanf("%lf", &xValue);
//                getchar(); // Clear the newline from the buffer
//            }
//
//            double result = EvaluatePostfix(postfixStack, xValue);
//            printf("\n>>> RESULT: %.4f\n", result);
//
//            // 5. Cleanup
//            // Free the stacks to prevent memory leaks
//            // Make sure your FreeStack function also frees the Tokens inside!
//            FreeStack(infixStack);
//            FreeStack(postfixStack);
//        }
//    }
//
//    return 0;
//}
//
//void printStack(Stack* stack, const char* label) {
//    if (stack->top == -1) {
//        printf("%s: Stack is empty.\n", label);
//        return;
//    }
//
//    printf("\n--- %s ---\n", label);
//    // We print from 0 to top-1 to see the sequence
//    for (int i = 0; i < stack->top + 1; i++) {
//        Token t = stack->items[i];
//        switch (t.type) {
//        case TOKEN_NUMBER:   printf("[%d] NUMBER: %g\n", i, t.numberValue); break;
//        case TOKEN_OPERATOR: printf("[%d] OPERATOR: %c\n", i, t.operatorValue); break;
//        case TOKEN_VARIABLE: printf("[%d] VARIABLE: %c\n", i, t.variableName); break;
//        case TOKEN_FUNCTION: printf("[%d] FUNCTION: %s\n", i, t.functionName); break;
//        case TOKEN_LPAREN:   printf("[%d] LPAREN\n", i); break;
//        case TOKEN_RPAREN:   printf("[%d] RPAREN\n", i); break;
//        }
//    }
//    printf("------------------------------------------\n");
//}
//
//// ... your removeWhitespace remains the same ...
//
//char* removeWhitespace(char* str) {
//    int i = 0, j = 0;
//    while (str[i]) {
//        if (str[i] != ' ' && str[i] != '\t') {
//            str[j++] = str[i];
//        }
//        i++;
//    }
//    str[j] = '\0';
//    return str;
//}
