#pragma once

#include "parser.h"
#include "math.h"

double EvaluatePostfix(Stack* stack, double xValue);
double ApplyOperator(double leftValue, double rightValue, char operat);
double ApplyFunction(double xValue, char* functionName);
double DegreesToRadians(double degrees);