#pragma once

// Maximum number of rows in symbol table
#define SYMBOL_TABLE_MAX_SIZE 2048

// Inspired from https://stackoverflow.com/a/17338512
#define CALL(ptr, method, ...) ((ptr)->method((ptr), __VA_ARGS__))
#define CALL_NOARGS(ptr, method) ((ptr)->method((ptr)))

// Input buffer size
#define BUFFER_SIZE 1 << 20

// Lexeme max size
#define LEXEME_MAX_SIZE 500

// Error buffer max size
#define ERROR_BUF_MAX_SIZE 5192

// Grammar specific. Overshot for memory safety
#define NUM_TOKENS 60
#define NUM_TERMINALS 60
#define NUM_NONTERMINALS 60
#define NUM_RULES 96

// Maximum number of alternatives in a production rule
#define MAX_PRODUCTION_ALTERNATIVES 10
