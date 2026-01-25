#include "evaluator.h"

double EvaluatePostfix(Stack* stack, double xValue)
{
}

double ApplyOperator(double leftValue, double rightValue, char operat)
{
	switch (operat) {
	case '+': return leftValue + rightValue;
	case '-': return leftValue - rightValue;
	case '*': return leftValue * rightValue;
	case '/': return leftValue / rightValue;
	case '^': return pow(leftValue, rightValue);
	}
}

double ApplyFunction(double xValue, char* functionName)
{
	if (functionName == NULL) {
		fprintf(stderr, "Evaluator Error: NULL function name in ApplyFunction\n");
		exit(EXIT_FAILURE);
	}
	else if (strcmp(functionName, "sin") == 0) {
		return sin(xValue);
	}
	else if(strcmp(functionName, "cos") == 0) {
		return cos(xValue);
	}
	else if(strcmp(functionName, "tan") == 0) {
		return tan(xValue);
	}
	else if(strcmp(functionName, "asin") == 0) {
		return asin(xValue);
	}
	else if(strcmp(functionName, "acos") == 0) {
		return acos(xValue);
	}
	else if(strcmp(functionName, "atan") == 0) {
		return atan(xValue);
	}
	else if(strcmp(functionName, "sqrt") == 0) {
		return sqrt(xValue);
	}
	else if(strcmp(functionName, "log") == 0) {
		return log10(xValue);
	}
	else if(strcmp(functionName, "ln") == 0) {
		return log(xValue);
	}
	else {
		fprintf(stderr, "Evaluator Error: Unknown function name '%s' in ApplyFunction\n", functionName);
		exit(EXIT_FAILURE);
	}
}

double DegreesToRadians(double degrees)
{
	return degrees * (PI / 180.0);
}
