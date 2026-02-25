#pragma once

#include "../Grammar/grammar_t.h"
#include "../Tokens/tokens.h"

#define PARSE_ERR -1
#define PARSE_SYN -2

typedef struct parse_table_t parse_table_t;

struct parse_table_t {
  int** table;
  grammar_t* grammar;

  void (*build)(parse_table_t* self);
  int (*get_rule)(parse_table_t* self, int nt_id, token_t token);
  void (*print_csv)(parse_table_t* self, const char* filename);
  void (*call_destructor)(parse_table_t* self);
};

parse_table_t* new_parse_table(grammar_t* grammar);
