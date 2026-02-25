#pragma once

#include "../Grammar/grammar_symbol_t.h"
#include "../Lexer/lexer_record_t.h"

typedef struct parse_tree_node_t parse_tree_node_t;

// Abstract representation of a tree node using a fixed-size array
struct parse_tree_node_t {
  grammar_symbol_t symbol;
  lexer_record_t record;

  int num_children;
  parse_tree_node_t* children[MAXIMUM_SYMBOLS_PER_RULE];
};

extern parse_tree_node_t* create_terminal_node(lexer_record_t lexer_record);
extern parse_tree_node_t* create_non_terminal_node(non_terminal_t nt);
extern void free_parse_tree(parse_tree_node_t* root);
