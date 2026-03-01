/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "parserDef.h"
#include "lexer.h"
#include "lexerDef.h"
#include "parser.h"

// This project uses OOP style CALL and CALL_NOARGS macros
// Please refer to defines.h to see their meaning. They are used throughout the proj

void unimplemented();
void run_lexical_analysis(char* argv[]);
void run_parser(char* argv[], grammar_t* grammar, parse_table_t* pt);
void measure(char* argv[], grammar_t* grammar, parse_table_t* pt);

void display_menu();

int main(int argc, char* argv[]) {
  if (argc != 3) {
    printf("Invalid argument passed\n");
    printf("FORMAT: %s <srcfile> <destfile>", argv[0]);
    exit(EXIT_FAILURE);
  }

  grammar_t* grammar = new_grammar();
  CALL(grammar, load, "grammar.txt");
  parse_table_t* pt = new_parse_table(grammar);
  CALL(pt, build, pt->sych_list, pt->sych_list_size);

  printf("FIRST(x) and FOLLOW(x) automated\n");
  printf("PARSE TABLE GENERATED\n");

  char input[256];
  while (true) {
    memset(input, 0x00, sizeof(input));

    display_menu();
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
      FILE* src_file     = fopen(argv[1], "r");
      input_reader_t* in = new_input_reader(src_file);
      char c;
      while ((c = CALL_NOARGS(in, next_char)) != EOF) {
        if (c == '%') {
          while ((c = CALL_NOARGS(in, next_char)) != '\n' && c != EOF) {
            continue;
          }
        }
        fprintf(stdout, "%c", c);
      }
    } else if (choice == 2) {
      run_lexical_analysis(argv);
    } else if (choice == 3) {
      run_parser(argv, grammar, pt);
    } else if (choice == 4) {
      measure(argv, grammar, pt);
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

void display_menu() {
  printf("------------\n");
  printf("(0) Exit\n");
  printf("(1) Remove commments and print to stdout\n");
  printf("(2) Run lexical analysis\n");
  printf("(3) Generate parse tree\n");
  printf("(4) Runtime measurement of parser and lexer\n");
  printf("------------\n");
}

void run_lexical_analysis(char* argv[]) {
  FILE* src_file     = fopen(argv[1], "r");

  symbol_table_t* st = new_symbol_table();
  CALL_NOARGS(st, pre_load_keywords);

  dfa_t* dfa         = new_DFA();
  input_reader_t* in = new_input_reader(src_file);
  lexer_t* lexer     = new_lexer(in, st, dfa);
  CALL(lexer, dump_tokenized_file, stdout);
  fflush(stdout);

  CALL_NOARGS(st, call_destructor);
  CALL_NOARGS(in, close);
  fclose(src_file);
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

void measure(char* argv[], grammar_t* grammar, parse_table_t* pt) {
  FILE* src_file     = fopen(argv[1], "r");

  symbol_table_t* st = new_symbol_table();
  CALL_NOARGS(st, pre_load_keywords);

  dfa_t* dfa         = new_DFA();
  input_reader_t* in = new_input_reader(src_file);
  lexer_t* lexer     = new_lexer(in, st, dfa);

  parser_t* parser   = new_parser(grammar, pt, lexer);
  clock_t start_time = clock();
  CALL_NOARGS(parser, parse_grammar);
  clock_t end_time = clock();
  clock_t diff     = end_time - start_time;
  printf("CPU TIME: %lf\n", (double)(diff));
  printf("CPU TIME (SECONDS): %lf\n", (double)(diff) / CLOCKS_PER_SEC);
}
