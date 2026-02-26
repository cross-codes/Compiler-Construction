/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#pragma once

#include <stdio.h>
#include "input_reader.h"
#include "lexerDef.h"
#include "tokens.h"

typedef struct lexer_t lexer_t;

struct lexer_t {
  input_reader_t* reader;
  symbol_table_t* st;
  char curr_lxm[LEXEME_MAX_SIZE];
  dfa_t* dfa;
  FILE* dev_null;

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
  token_t (*next_token)(lexer_t* lx, FILE* file);

  lexer_record_t (*next_record)(lexer_t* lx);
};

/*
 * Creates a new instance of the lexer
 */
lexer_t* new_lexer(input_reader_t* reader, symbol_table_t* st, dfa_t* dfa);
