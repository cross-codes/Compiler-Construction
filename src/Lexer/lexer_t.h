#pragma once

#include <stdio.h>
#include "../DoubleBuffer/input_reader_t.h"
#include "../SymbolTable/symbol_table.h"
#include "../Tokens/tokens.h"
#include "dfa.h"

typedef struct lexer_t lexer_t;

struct lexer_t {
  input_reader_t* reader;
  symbol_table_t* st;
  char curr_lxm[LEXEME_MAX_SIZE];
  dfa_t* dfa;

  /*
   * Dumps the tokenized version of the input file into the provided file
   *
   * Usage: CALL(lexer, dump_tokenized_file, <file>)
   */
  void (*dump_tokenized_file)(lexer_t* lx, FILE* file);

  /*
   * Returns the next token from the buffered input
   *
   * Usage: CALL_NOARGS(lexer, next_token)
   */
  token_t (*next_token)(lexer_t* lx, FILE *file);
};

/*
 * Creates a new instance of the lexer
 */
lexer_t* new_lexer(input_reader_t* reader, symbol_table_t* st, dfa_t* dfa);
