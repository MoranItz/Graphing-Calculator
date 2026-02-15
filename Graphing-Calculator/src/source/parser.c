#include "parser.h"

// Converts a stack of tokens from Infix (3+4) to Postfix (3 4 +)
// Input: stack - The stack produced by the Tokenizer
// Output: A new stack containing tokens in Reverse Polish Notation (RPN)
Stack* ShuntingYardAlgorithm(Stack* stack)
{
    Stack* outputStack = InitializeStack();
    Stack* operatorStack = InitializeStack();

    while (!IsEmpty(stack)) {
        Token tempToken = Pop(stack);

        switch (tempToken.type) {
        case TOKEN_NUMBER:
        case TOKEN_VARIABLE:
            Push(outputStack, tempToken);
            break;

        case TOKEN_LPAREN:
        case TOKEN_FUNCTION:
            Push(operatorStack, tempToken);
            break;

        case TOKEN_RPAREN:
            HandleParenthasisInSya(operatorStack, outputStack);
            break;

        case TOKEN_OPERATOR:
            // Pass the current operator to the handler
            HandlePrecedenceOperators(operatorStack, outputStack, tempToken);
            break;
        }
    }

    while (!IsEmpty(operatorStack)) {
        Token remaining = Pop(operatorStack);
        // If there's an '(' left, the user forgot a ')'
        if (remaining.type != TOKEN_LPAREN) {
            Push(outputStack, remaining);
        }
    }

    // Free the temporary stack structure (and its array), but not the tokens
    free(operatorStack->items);
    free(operatorStack);

    return outputStack;

}

// Pass current so we know what we are comparing the stack against
// Input: operatorStack - stack of operators waiting to be output, outputStack - stack of tokens in RPN,
// current - the operator token we are trying to place
// Output: None, but the operatorStack and outputStack may be modified by moving operators from one to the other
void HandlePrecedenceOperators(Stack* operatorStack, Stack* outputStack, Token current)
{
    while (!IsEmpty(operatorStack)) {
        Token topToken = Peek(operatorStack);

        // Parentheses on the operator stack act as a boundary
        if (topToken.type == TOKEN_LPAREN) break;

        int topPrec = GetPrecedence(topToken);
        int currPrec = GetPrecedence(current);

        // If top is stronger, or they are equal and current is left-associative
        if (topPrec > currPrec || (topPrec == currPrec && !IsRightAssociative(current))) {
            Push(outputStack, Pop(operatorStack));
        }
        else {
            break;
        }
    }
    Push(operatorStack, current);

}

// This function handles the logic for when a right parenthasis is encountered in the Shunting Yard Algorithm.
// Input: operatorStack - stack of operators waiting to be output, outputStack - stack of tokens in RPN
// Output: None, but the operatorStack and outputStack may be modified by moving operators from one to the other
void HandleParenthasisInSya(Stack* operatorStack, Stack* outputStack)
{
    // Move operators from the operator stack to the output stack untill finding closing parenthasis
    while (!IsEmpty(operatorStack) && Peek(operatorStack).type != TOKEN_LPAREN) {
        Push(outputStack, Pop(operatorStack));
    }
    if (!IsEmpty(operatorStack)) { Pop(operatorStack); } // Pop the left parenthasis ')'

    // If a function is waiting for the parenthasis
    if (!IsEmpty(operatorStack) && Peek(operatorStack).type == TOKEN_FUNCTION) {
        Push(outputStack, Pop(operatorStack));
    }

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
    free(stack->items);
    free(stack);
    return reversedStack;

}

// This function retrieves the precedence of a given operator.
// Input: operat - the operator character
// Output: precedence value of the operator
int GetPrecedence(Token token) {
    if (token.type == TOKEN_FUNCTION) return 5; // Functions are very high precedence

    if (token.type != TOKEN_OPERATOR) return 0;

    switch (token.operatorValue) {
    case '~': return 6; // Unary minus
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
    if (token.type == TOKEN_OPERATOR) {
        if (token.operatorValue == '^' || token.operatorValue == '~') {
            return true;
        }
    }
    return false;

}
