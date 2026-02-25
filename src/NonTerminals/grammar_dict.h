#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "../defines.h"

#define GRAMMAR_HASH_SIZE 256

typedef struct grammar_dict_entry_t grammar_dict_entry_t;
typedef struct grammar_dict_t grammar_dict_t;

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
