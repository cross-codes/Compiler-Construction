/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#pragma once

// Maximum number of rows in symbol table
#define SYMBOL_TABLE_MAX_SIZE 2048

#define CALL(ptr, method, ...) ((ptr)->method((ptr), __VA_ARGS__))
#define CALL_NOARGS(ptr, method) ((ptr)->method((ptr)))

// Input buffer size
#define BUFFER_SIZE 1 << 20

// Lexeme max size
#define LEXEME_MAX_SIZE 500

// Error buffer max size
#define ERROR_BUF_MAX_SIZE 5192

// Grammar specific. These are more than expected for memory safety
#define NUM_TOKENS 60
#define NUM_TERMINALS 60
#define NUM_NONTERMINALS 60
#define NUM_RULES 96

// Max size of the stack implemented as a fixed size array
#define MAX_STACK_SIZE 2048

// Hash size for hashing terminals and non terminals. Is less than 60 + 60
#define GRAMMAR_HASH_SIZE 256

// Maximum number of alternatives in a production rule
#define MAXIMUM_SYMBOLS_PER_RULE 10
