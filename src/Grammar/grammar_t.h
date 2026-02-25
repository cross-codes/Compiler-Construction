#pragma once

#include <stdbool.h>
#include "../NonTerminals/grammar_dict.h"
#include "../Set/terminal_set_t.h"
#include "../Tokens/tokens.h"
#include "../defines.h"
#include "rule_t.h"

typedef struct grammar_t grammar_t;

struct grammar_t {
  grammar_rule_t productions[NUM_RULES];
  int num_rules;

  terminal_set_t** first_sets;
  terminal_set_t** follow_sets;

  grammar_dict_t* nt_dict;

  void (*load_and_compute)(grammar_t* self, const char* fp);
  terminal_set_t* (*get_first)(grammar_t* self, int nt_id);
  terminal_set_t* (*get_follow)(grammar_t* self, int nt_id);
  void (*print_sets)(grammar_t* self);
  void (*call_destructor)(grammar_t* self);
};

extern grammar_t* new_grammar();
