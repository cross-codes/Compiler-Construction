#pragma once

#include <stddef.h>
#include "grammar_symbol_t.h"

typedef struct grammar_rule_t grammar_rule_t;

// Struct for representing a production rule
// The body is once again fixed size (10), and this is verified to be safe for
// the current grammar atleast
struct grammar_rule_t {
  int rule_number; // 0 based -indexing for debugging
  non_terminal_t non_terminal_symbol;
  size_t body_length; // number of terms in the RHS
  grammar_symbol_t body[MAXIMUM_SYMBOLS_PER_RULE]; // All of the terms in the RHJS
};
