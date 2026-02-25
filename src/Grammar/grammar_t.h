#pragma once

#include <stdbool.h>
#include "../NonTerminals/grammar_dict.h"
#include "../Set/terminal_set_t.h"
#include "../Tokens/tokens.h"
#include "../defines.h"
#include "rule_t.h"

typedef struct grammar_t grammar_t;

// Abstract representation of the grammar
struct grammar_t {
  grammar_rule_t productions[NUM_RULES]; // Array of rules
  int num_rules;

  terminal_set_t** first_sets; // First set for each non terminal
  terminal_set_t** follow_sets; // Follow set for each non terminal

  grammar_dict_t* nt_dict; // Unordered map for O(1) lookup


  /*
   * Loads the grammar from a text file and creates the grammar
   *
   * Usage: CALL(grammar, load_and_compute, fp)
   */
  void (*load_and_compute)(grammar_t* self, const char* fp);

  /*
   * Returns FIRST(x) for input x (non terminal id needs to be provided)
   *
   * Usage: CALL(grammar, get_first, nt_id)
   */
  terminal_set_t* (*get_first)(grammar_t* self, int nt_id);

  /*
   * Returns FOLLOW(x) for input x (non terminal id needs to be provided)
   *
   * Usage: CALL(grammar, get_first, nt_id)
   */
  terminal_set_t* (*get_follow)(grammar_t* self, int nt_id);

  /*
   * Debugging utility to print sets
   *
   * Usage: CALL_NOARGS(grammar, print_sets)
   */
  void (*print_sets)(grammar_t* self);

  /*
   * Utility to free allocated memory
   *
   * Usage: CALL_NOARGS(grammar, call_destructor)
   */
  void (*call_destructor)(grammar_t* self);
};

extern grammar_t* new_grammar();
