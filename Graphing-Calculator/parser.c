#include "parser.h"

// Converts a stack of tokens from Infix (3+4) to Postfix (3 4 +)
// Input: infixStack - The stack produced by your Tokenizer
// Output: A new stack containing tokens in Reverse Polish Notation (RPN)
Stack* ShuntingYardAlgorithm(Stack* stack)
{
    return stack;
}

// This function reverses the order of tokens in a stack.
// Input: stack - pointer to the stack to be reversed
// Output: pointer to the new stack with tokens in reversed order
Stack* ReverseStack(Stack* stack)
{
    Stack* reversedStack = InitializeStack();
    // Runs through entire old stack and reverses it while emptying it.
    while (!IsEmpty(stack)) {
        Token tempToken = Pop(stack);
        Push(reversedStack, tempToken);
    }
    free(stack);
    return reversedStack;

}

// This function retrieves the precedence of a given operator.
// Input: operat - the operator character
// Output: precedence value of the operator
int GetPrecedence(Token token) {
    if (token.type == TOKEN_FUNCTION) return 5; // Functions are very "strong"

    if (token.type != TOKEN_OPERATOR) return 0;

    switch (token.operatorValue) {
    case '!': return 5;
    case '^': return 4;
    case '*': case '/': case '%': return 3;
    case '+': case '-': return 2;
    default:  return 0; // Including '(' and ')'
    }
}

// This function checks if a given operator is right associative.
// Input: operat - the operator character
// Output: true if the operator is right associative, false otherwise
bool IsRightAssociative(Token token)
{
    return token.type == TOKEN_OPERATOR && token.operatorValue == '^';
}
