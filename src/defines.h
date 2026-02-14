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
