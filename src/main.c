#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Lexer/lexer_t.h"
#include "SymbolTable/symbol_table.h"

void unimplemented() {
  fprintf(stderr, "UNIMPLEMENTED\n");
}

int main(int argc, char* argv[]) {
  if (argc != 3) {
    printf("Invalid argument passed\n");
    printf("FORMAT: %s <srcfile> <destfile>", argv[0]);
    exit(EXIT_FAILURE);
  }

  char input[256];
  while (true) {
    memset(input, 0x00, sizeof(input));

    printf("Enter choice: ");
    fgets(input, sizeof(input), stdin);
    if (!isdigit(input[0])) {
      printf("Invalid input, try again\n");
      continue;
    }

    int choice = atoi(input);
    if (choice == 0) {
      printf("Exiting...\n");
      exit(EXIT_SUCCESS);
    } else if (choice == 1) {
      unimplemented();
    } else if (choice == 2) {
      FILE* src_file     = fopen(argv[1], "r");
      FILE* dst_file     = fopen(argv[2], "w");

      symbol_table_t* st = new_symbol_table();
      CALL_NOARGS(st, pre_load_keywords);

      dfa_t* dfa         = new_DFA();
      input_reader_t* in = new_input_reader(src_file);
      lexer_t* lexer     = new_lexer(in, st, dfa);
      CALL(lexer, dump_tokenized_file, dst_file);
      fflush(dst_file);
      fclose(src_file);
      fclose(dst_file);

      CALL_NOARGS(st, call_destructor);
      CALL_NOARGS(in, close);
      printf("Lexical analysis finished, check output file\n");
    } else if (choice == 3) {
      unimplemented();
    } else if (choice == 4) {
      unimplemented();
    } else {
      printf("Invalid input, try again\n");
    }
  }
}
