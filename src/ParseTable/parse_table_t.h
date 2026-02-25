#pragma once

#include "../Grammar/grammar_t.h"
#include "../Tokens/tokens.h"

#define PARSE_ERR -1
#define PARSE_SYN -2

typedef struct parse_table_t parse_table_t;

// Abstract representation of the parse table from scratch
struct parse_table_t {
  int** table;         // The table itself
  grammar_t* grammar;  // Abstract view of grammar

  // Added some keywords, but might be too aggressive
  token_t sych_list[11];
  int sych_list_size;

  /*
   * Builds the parse table using all the production rules
   *
   * Usage: CALL_NOARGS(pt, build)
   */
  void (*build)(parse_table_t* self, token_t sychList[], int sychListSz);

  /*
   * Obtain the rule in the parse table (or error/syn) for that row and col
   *
   * Usage: CALL(pt, get_rule, nt_id, token)
   */
  int (*get_rule)(parse_table_t* self, int nt_id, token_t token);

  /*
   * Frees all allocated memory
   *
   * Usage: CALL_NOARGS(pt, call_destructor)
   */
  void (*call_destructor)(parse_table_t* self);
};

parse_table_t* new_parse_table(grammar_t* grammar);
