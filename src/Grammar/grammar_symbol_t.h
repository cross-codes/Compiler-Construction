#pragma once
#include "../Tokens/tokens.h"

typedef token_t terminal_t;
typedef int non_terminal_t;
typedef struct grammar_symbol_t grammar_symbol_t;

typedef enum symbol_type_t { NON_TERMINAL, TERMINAL } symbol_type_t;

struct grammar_symbol_t {
  symbol_type_t symbol_type;
  union {
    terminal_t terminal;
    non_terminal_t non_terminal;
  };
};
