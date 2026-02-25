#pragma once

#include "../Grammar/grammar_t.h"
#include "../Lexer/lexer_t.h"
#include "../Stack/parse_state_stack_t.h"
#include "parse_table_t.h"
#include "parse_tree_node_t.h"

typedef struct parser_t parser_t;

struct parser_t {
  grammar_t* grammar;
  parse_table_t* table;
  lexer_t* lexer;

  int last_line_reported;
  bool error_detected;

  parse_tree_node_t* (*parse)(parser_t* self);
  void (*print_tree)(parser_t* self, parse_tree_node_t* root, FILE* fp);
  void (*call_destructor)(parser_t* self);
};

parser_t* new_parser(grammar_t* g, parse_table_t* pt, lexer_t* lex);
