#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Grammar/grammar_t.h"
#include "Lexer/lexer_t.h"
#include "ParseTable/parse_table_t.h"
#include "Parser/parser_t.h"
#include "SymbolTable/symbol_table.h"

void unimplemented();
void run_lexical_analysis(char* argv[]);
void run_parser(char* argv[], grammar_t* grammar, parse_table_t* pt);

int main(int argc, char* argv[]) {
  if (argc != 3) {
    printf("Invalid argument passed\n");
    printf("FORMAT: %s <srcfile> <destfile>", argv[0]);
    exit(EXIT_FAILURE);
  }

  grammar_t* grammar = new_grammar();
  CALL(grammar, load_and_compute, "grammar.txt");
  parse_table_t* pt = new_parse_table(grammar);
  CALL(pt, build, pt->sych_list, pt->sych_list_size);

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
      break;
    } else if (choice == 1) {
      unimplemented();
    } else if (choice == 2) {
      run_lexical_analysis(argv);
    } else if (choice == 3) {
      run_parser(argv, grammar, pt);
    } else if (choice == 4) {
      unimplemented();
    } else {
      printf("Invalid input, try again\n");
    }
  }

  CALL_NOARGS(pt, call_destructor);
  CALL_NOARGS(grammar, call_destructor);

  return EXIT_SUCCESS;
}

void unimplemented() {
  fprintf(stderr, "UNIMPLEMENTED\n");
}

void run_lexical_analysis(char* argv[]) {
  FILE* src_file     = fopen(argv[1], "r");
  FILE* dst_file     = fopen(argv[2], "w");

  symbol_table_t* st = new_symbol_table();
  CALL_NOARGS(st, pre_load_keywords);

  dfa_t* dfa         = new_DFA();
  input_reader_t* in = new_input_reader(src_file);
  lexer_t* lexer     = new_lexer(in, st, dfa);
  CALL(lexer, dump_tokenized_file, dst_file);
  fflush(dst_file);

  CALL_NOARGS(st, call_destructor);
  CALL_NOARGS(in, close);
  fclose(src_file);
  fclose(dst_file);
  printf("Lexical analysis finished, check output file\n");
}

void run_parser(char* argv[], grammar_t* grammar, parse_table_t* pt) {
  FILE* src_file     = fopen(argv[1], "r");
  FILE* dst_file     = fopen(argv[2], "w");

  symbol_table_t* st = new_symbol_table();
  CALL_NOARGS(st, pre_load_keywords);

  dfa_t* dfa              = new_DFA();
  input_reader_t* in      = new_input_reader(src_file);
  lexer_t* lexer          = new_lexer(in, st, dfa);

  parser_t* parser        = new_parser(grammar, pt, lexer);
  parse_tree_node_t* root = CALL_NOARGS(parser, parse_grammar);
  CALL(parser, inorder_walk, root, dst_file);
  fflush(dst_file);

  CALL_NOARGS(parser, call_destructor);
  CALL_NOARGS(st, call_destructor);
  CALL_NOARGS(in, close);
  fclose(src_file);
  fclose(dst_file);
  printf("Parsing complete. Check output file\n");
}
