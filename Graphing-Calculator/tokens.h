#pragma once


typedef enum TokenType {
	TOKEN_NUMBER,
	TOKEN_VARIABLE,
	TOKEN_OPERATOR,
	TOKEN_FUNCTION,
	TOKEN_LPAREN,
	TOKEN_RPAREN
} TokenType;

typedef struct Token {
	TokenType type;
	union value
	{
		double numberValue; // Used if type is TOKEN_NUMBER
		char operatorValue;  // Used if type is TOKEN_OPERATOR
		char variableName;  // Used if type is TOKEN_VARIABLE
		char* functionName; // Used if type is TOKEN_FUNCTION
	};
	const char* funcName; // Used if type is TOKEN_FUNCTION

} Token;