#pragma once

#include <stddef.h>
#include "grammar_symbol_t.h"

typedef struct grammar_rule_t grammar_rule_t;
typedef int rule_num;

struct grammar_rule_t {
  rule_num rule_number;
  non_terminal_t non_terminal_symbol;
  size_t body_length;
  grammar_symbol_t body[MAX_PRODUCTION_ALTERNATIVES];
};
