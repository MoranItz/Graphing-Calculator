#define _CRT_SECURE_NO_WARNINGS
#include "tokenizer.h"

// This function tokenizes the given mathematical expression into a stack of tokens.
// Input: expression - the mathematical expression as a string
// Output: pointer to a stack containing the tokens
Stack* Tokenize(const char* expression)
{
	Stack* stack = InitializeStack();
	int expectsOperator = 0, numberOfExpressions = 0; // Flag to track if an operator is expected
	Token currentToken, lastToken;

	for (const char* p = expression; *p != '\0'; p++) {
		// Skip whitespace characters
		if (isdigit(*p) || *p == '.') {
			currentToken = ReadNumber(&p);
			Push(stack, currentToken);
			expectsOperator = 0;
		}
		else if (isalpha(*p)) {
			currentToken = ReadWord(&p);

			switch (currentToken.type) {
				case TOKEN_FUNCTION:
				case TOKEN_NUMBER:
				case TOKEN_VARIABLE:
				case TOKEN_RPAREN:
					if (numberOfExpressions && lastToken.type != TOKEN_OPERATOR && lastToken.type != TOKEN_LPAREN) {
						// Implicit multiplication (e.g., 2x, 3sin(x), (2)(3))
						Token multToken;
						multToken.type = TOKEN_OPERATOR;
						multToken.operatorValue = '*';
						Push(stack, multToken);
					}
			}

			Push(stack, currentToken);
			expectsOperator = 0;
		}
		else {
			currentToken = ReadOperator(&p);

			if (currentToken.type == TOKEN_RPAREN) {
				expectsOperator = 0;
			}
			else {
				expectsOperator = 1;
			}

			if (currentToken.type == TOKEN_OPERATOR && currentToken.operatorValue == '-' && !expectsOperator) {
				currentToken.operatorValue = '~'; // Unary minus
			}

			Push(stack, currentToken);
		}
		lastToken = currentToken;
		numberOfExpressions++;
	}
	return stack;

}

// This function checks if the given character is a digit or a decimal point.
// Input: value - character to be checked
// Output: true if the character is a digit or a decimal point, false otherwise
bool IsDigit(char value)
{
	return (value >= '0' && value <= '9') || (value == '.');

}

// This function checks if the given character is a letter (a-z or A-Z).
// Input: value - character to be checked
// Output: true if the character is a letter, false otherwise
bool IsLetter(char value)
{
	return (value >= 'a' && value <= 'z') || (value >= 'A' && value <= 'Z');

}

// This function checks if the given expression starts with a supported function name.
// Input: expression - pointer to the current position in the expression string
// Output: true if the expression starts with a supported function name, false otherwise
bool IsFunction(const char* expression)
{
	// For each supported function, check if the expression starts with that function name
	for (int i = 0; SUPPORTED_FUNCTIONS[i] != NULL; i++) {
		const char* func = SUPPORTED_FUNCTIONS[i];
		int j = 0;
		// Gather characters while they match
		while (func[j] != '\0' && expression[j] != '\0' && func[j] == expression[j]) {
			j++;
		}
		if (func[j] == '\0') {
			return true;
		}
	}
	return false;

}

// This function retrieves the index of a supported function given its name.
// Input: function - name of the function
// Output: index of the function in the SUPPORTED_FUNCTIONS array, or -1 if not found
int GetFunctionIndex(const char* function)
{
	// For each supported function, check if it matches the given function name
	for (int i = 0; SUPPORTED_FUNCTIONS[i] != NULL; i++) {
		if (strcmp(function, SUPPORTED_FUNCTIONS[i]) == 0) {
			return i;
		}
	}
	return -1; // Not a part of supported functions

}

// This function retrieves the value of a constant given its name.
// Input: constantName - name of the constant
// Output: value of the constant, or -1 if not found
double GetConstantValue(const char* constantName)
{
	// For each constant, check if it matches the given constant name
	for (int i = 0; CONSTANTS[i].name != NULL; i++) {
		if (strcmp(constantName, CONSTANTS[i].name) == 0) {
			return CONSTANTS[i].value;
		}
	}
	return -1; // Return -1 to indicate "Not a constant"

}

// This function reads a number from the expression string and returns it as a Token.
// Input: expressionPtr - pointer to the current position in the expression string
// Output: Token representing the number read from the expression
Token ReadNumber(const char** expressionPointer)
{
	Token token;
	char* valuePointer;

	// Convert the string to a double
	token.type = TOKEN_NUMBER;
	token.numberValue = strtod(*expressionPointer, &valuePointer);

	// If the number has more than one character (including '.'),
	// advance the pointer so the loop continues after the number.
	if (valuePointer - *expressionPointer > 1) {
		*expressionPointer = valuePointer - 1;
	}
	return token;

}

// This function reads an operator from the expression string and returns it as a Token.
// Input: expressionPtr - pointer to the current position in the expression string
// Output: Token representing the operator read from the expression
Token ReadOperator(const char** expressionPointer)
{
	Token token;
	
	switch (**expressionPointer) {
	case '+': case '-': case '*': case '/': case '^':
		token.type = TOKEN_OPERATOR;
		token.operatorValue = **expressionPointer;
		break;
	case '(':
		token.type = TOKEN_LPAREN;
		token.lprnChar = **expressionPointer;
		break;
	case ')':
		token.type = TOKEN_RPAREN;
		token.rprnChar = **expressionPointer;
		break;
	default:
		fprintf(stderr, "Lexer Error: Unknown operator/Unexpected character '%c' in ReadOperator function\n", **expressionPointer);
		exit(EXIT_FAILURE);
	}

	return token;

}

// This function reads a word (function name, constant, or variable) from the expression string
// and returns it as a Token.
// Input: expressionPtr - pointer to the current position in the expression string
// Output: Token representing the word read from the expression
Token ReadWord(const char** expressionPointer)
{
	Token token;
	char buffer[TEMP_BUFFER_SIZE];
	int i = 0;

	// Gather characters while they are alphabetic
	while (isalpha(**expressionPointer) && i < TEMP_BUFFER_SIZE - 1) {
		buffer[i++] = **expressionPointer;
		(*expressionPointer)++;
	}
	// Add null terminator
	buffer[i] = '\0';
	(*expressionPointer)--;

	// Check if the gathered word is a supported function
	int functionIndex = GetFunctionIndex(buffer);
	if (functionIndex != -1) {
		token.type = TOKEN_FUNCTION;
		token.functionName = SUPPORTED_FUNCTIONS[functionIndex];
	}
	else {
		// Check if the gathered word is a known constant
		double constVal = GetConstantValue(buffer);
		if (constVal != -1) {
			token.type = TOKEN_NUMBER;
			token.numberValue = constVal;
		}
		// Check if the gathered word is a single variable
		else if (strlen(buffer) == 1) {
			token.type = TOKEN_VARIABLE;
			token.variableName = buffer[0];
		}
		// Unknown identifier
		else {
			fprintf(stderr, "Error: Unknown identifier '%s' in ReadWord function\n", buffer);
			exit(EXIT_FAILURE);
		}
	}
	return token;

}
