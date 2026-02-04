#pragma once
#include "../Tokens/tokens.h"
#include "../defines.h"

typedef struct symbol_table_entry_t symbol_table_entry_t;

struct symbol_table_entry_t {
  char* lexeme;                       // Example: _main
  token_t token;                      // Example : TK_MAIN
  int lnn;                            // Line number where first seen
  struct symbol_table_entry_t* next;  // Hash table collision linked list
};
