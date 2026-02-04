#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Lexer/lexer_t.h"
#include "SymbolTable/symbol_table.h"

int main(int argc, char* argv[]) {
  if (argc != 3) {
    printf("Invalid argument passed\n");
    printf("FORMAT: %s <srcfile> <destfile>", argv[0]);
    exit(EXIT_FAILURE);
  }

  FILE* src_file     = fopen(argv[1], "r");
  FILE* dst_file     = fopen(argv[2], "w");

  symbol_table_t* st = new_symbol_table();
  CALL_NOARGS(st, pre_load_keywords);

  dfa_t* dfa         = new_DFA();
  input_reader_t* in = new_input_reader(src_file);
  lexer_t* lexer     = new_lexer(in, st, dfa);
  CALL(lexer, dump_tokenized_file, dst_file);

  CALL_NOARGS(st, call_destructor);
  CALL_NOARGS(in, close);

  return EXIT_SUCCESS;
}
