#include "evaluator.h"

// This function evaluates a postfix expression represented as a stack of tokens.
// Input: postfixStack - pointer to the stack containing the postfix expression
// 	  xValue - the value to substitute for the variable 'x'
// Output: the evaluated result as a double
double EvaluatePostfix(Stack* postfixStack, double xValue) {
    double valueStack[256];
    int top = -1;

    for (int i = 0; i <= postfixStack->top; i++) { // For every value in the stack
        Token t = postfixStack->items[i]; // Get the current token

        if (t.type == TOKEN_NUMBER) {
            valueStack[++top] = t.numberValue;
        }
        else if (t.type == TOKEN_VARIABLE) {
			valueStack[++top] = xValue; // Replace variable with xValue
        }
        else if (t.type == TOKEN_OPERATOR) {
			if (t.operatorValue == '~') { // Unary minus operator
                double val = valueStack[top--];
                valueStack[++top] = -val;
            }
			else { // For binary operators: +, -, *, /, ^
                double right = valueStack[top--];
                double left = valueStack[top--];

				// Apply the operator and push the result back onto the stack
                valueStack[++top] = ApplyOperator(left, right, t.operatorValue);
            }
        }
        else if (t.type == TOKEN_FUNCTION) {
            double arg = valueStack[top--];
            valueStack[++top] = ApplyFunction(arg, t.functionName);
        }
    }

    // The final result is the only thing left on the stack
    return valueStack[top];
}

// This function applies a binary operator to two operands.
// Input: leftValue - the left operand
// 	  rightValue - the right operand
// 	  operat - the operator character
// Output: the result of applying the operator
double ApplyOperator(double leftValue, double rightValue, char operat)
{
	switch (operat) {
	case '+': return leftValue + rightValue;
	case '-': return leftValue - rightValue;
	case '*': return leftValue * rightValue;
	case '/': 
		if (rightValue == 0) {
            fprintf(stderr, "Evaluator Error: Division by zero in ApplyOperator\n");
            exit(EXIT_FAILURE);
        }
        return leftValue / rightValue;
	case '^': return pow(leftValue, rightValue);
	}
}

// This function applies a mathematical function to a single operand.
// Input: xValue - the operand
// 	  functionName - the name of the function to apply
// Output: the result of applying the function
double ApplyFunction(double xValue, char* functionName)
{
	if (functionName == NULL) {
		fprintf(stderr, "Evaluator Error: NULL function name in ApplyFunction\n");
		exit(EXIT_FAILURE);
	}
	else if (strcmp(functionName, "sin") == 0) { return sin(DegreesToRadians(xValue)); }
	else if(strcmp(functionName, "cos") == 0) { return cos(DegreesToRadians(xValue)); }
	else if(strcmp(functionName, "tan") == 0) { return tan(DegreesToRadians(xValue)); }
	else if(strcmp(functionName, "asin") == 0) { return asin(DegreesToRadians(xValue)); }
	else if(strcmp(functionName, "acos") == 0) { return acos(DegreesToRadians(xValue)); }
	else if(strcmp(functionName, "atan") == 0) { return atan(DegreesToRadians(xValue)); }
	else if(strcmp(functionName, "sqrt") == 0) { return (xValue >= 0) ? sqrt(xValue) : NAN; }
	else if(strcmp(functionName, "log") == 0) { return log10(xValue); }
	else if(strcmp(functionName, "ln") == 0) { return log(xValue); }
	else if (strcmp(functionName, "abs") == 0) { return fabs(xValue); }
	else {
		fprintf(stderr, "Evaluator Error: Unknown function name '%s' in ApplyFunction\n", functionName);
		exit(EXIT_FAILURE);
	}
}

// This function converts degrees to radians.
// Input: degrees - angle in degrees
// Output: angle in radians
double DegreesToRadians(double degrees)
{
	return degrees * (PI / 180.0); // Conversion from degrees to radians
}
