#pragma once
#include "../Tokens/tokens.h"
#include "../defines.h"

typedef struct symbol_table_entry_t symbol_table_entry_t;

// Abstract representation of an entry in the symbol table
struct symbol_table_entry_t {
  char* lexeme;                       // The built up lexeme
  token_t token;                      // The associated token
  int lnn;                            // The line number
  struct symbol_table_entry_t* next;  // Hash collision chaining
};
