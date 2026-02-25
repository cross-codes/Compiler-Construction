#pragma once

#include "../Grammar/grammar_symbol_t.h"
#include "../Lexer/lexer_record_t.h"

typedef struct parse_tree_node_t parse_tree_node_t;

struct parse_tree_node_t {
  grammar_symbol_t symbol;
  lexer_record_t record;

  parse_tree_node_t* first_child;
  parse_tree_node_t* next_sibling;
};

extern parse_tree_node_t* create_terminal_node(lexer_record_t lexer_record);
extern parse_tree_node_t* create_non_terminal_node(non_terminal_t nt);
extern void free_parse_tree(parse_tree_node_t* root);
