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
	return 0.0;
}

double DegreesToRadians(double degrees)
{
	return 0.0;
}
