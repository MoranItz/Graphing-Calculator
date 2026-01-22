#pragma once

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
	"sqrt",
	"log",
	"ln",
	"exp",
	"abs",
	"floor",
	"ceil",
	NULL // Sentinel value to mark the end of the array
};

