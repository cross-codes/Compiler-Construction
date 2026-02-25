#pragma once
#include "../Tokens/tokens.h"

typedef token_t terminal_t;
typedef int non_terminal_t;
typedef struct grammar_symbol_t grammar_symbol_t;

typedef enum symbol_type_t { NON_TERMINAL, TERMINAL } symbol_type_t;

// This is a structure to represent what a grammar symbol looks like
// A grammar symbol could be a non terminal or a terminal
// Terminals are always tokens in the context of this parser, so they are typedefd
struct grammar_symbol_t {
  symbol_type_t symbol_type; // Can be NON_TERMINAL or TERMINAL
  union {
    terminal_t terminal;
    non_terminal_t non_terminal;
  }; // UNION for one of each type
};
