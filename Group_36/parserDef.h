/*
 * Group - 36
 * Akshaj Prashanth Rao - 2022B5A70289P
 * Sania Siddiqui - 2022B5A70395P
 * Avni Tongia - 2022B4A71312P
 * Nandini Banka - 2022B4A70592P
 * Shaswat - 2022B3A70518P
 */

#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "data_structures.h"
#include "tokens.h"

#include "defines.h"

typedef struct grammar_dict_entry_t grammar_dict_entry_t;
typedef struct grammar_dict_t grammar_dict_t;
typedef struct grammar_t grammar_t;


// NON-TERMINAL DICTIONARY -------------

struct grammar_dict_entry_t {
  char* lexeme;
  int id;
  grammar_dict_entry_t* next;
};

struct grammar_dict_t {
  grammar_dict_entry_t* buckets[GRAMMAR_HASH_SIZE];

  char* reverse_lookup[NUM_NONTERMINALS];
  int num_non_terminals;

  int (*get_or_insert)(grammar_dict_t* self, const char* lexeme);
  int (*lookup)(grammar_dict_t* self, const char* lexeme);
  void (*populate_from_file)(grammar_dict_t* self, const char* filepath);
  void (*destroy)(grammar_dict_t* self);
};

extern grammar_dict_t* new_grammar_dict();

// -------------------------------------


// GRAMMAR -----------------------------

// Abstract representation of the grammar
struct grammar_t {
  grammar_rule_t productions[NUM_RULES];  // Array of rules
  int num_rules;

  terminal_set_t** first_sets;   // First set for each non terminal
  terminal_set_t** follow_sets;  // Follow set for each non terminal

  grammar_dict_t* nt_dict;  // Unordered map for O(1) lookup

  /*
   * Loads the grammar from a text file and creates the grammar
   *
   * Usage: CALL(grammar, load_and_compute, fp)
   */
  void (*load)(grammar_t* self, const char* fp);

  /*
   * Returns FIRST(x) for input x (non terminal id needs to be provided)
   *
   * Usage: CALL(grammar, get_first, nt_id)
   */
  terminal_set_t* (*get_first_set)(grammar_t* self, int nt_id);

  /*
   * Returns FOLLOW(x) for input x (non terminal id needs to be provided)
   *
   * Usage: CALL(grammar, get_first, nt_id)
   */
  terminal_set_t* (*get_follow_set)(grammar_t* self, int nt_id);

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

// -------------------------------------
