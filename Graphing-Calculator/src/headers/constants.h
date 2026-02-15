#pragma once

#define PI 3.14159265358979323846
#define E  2.71828182845904523536

typedef struct Constant {
	const char* name;
	double value;
}Constant;

// Array of mathematical constants
static const Constant CONSTANTS[] = {
	{ "pi", 3.14159265358979323846 },
	{ "e", 2.71828182845904523536 },
	{ NULL, 0.0 } // Sentinel value to mark the end of the array
};

// Array of supported function names
static const char* SUPPORTED_FUNCTIONS[] = {
	"sin",
	"cos",
	"tan",
	"asin",
	"acos",
	"atan",
	"sqrt",
	"log",
	"ln",
	"abs",
	NULL // Sentinel value to mark the end of the array
};

