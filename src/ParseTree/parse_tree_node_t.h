#pragma once

#include "../Grammar/grammar_symbol_t.h"
#include "../Lexer/lexer_record_t.h"

typedef struct parse_tree_node_t parse_tree_node_t;

// Abstract representation of a tree node
// This is using the LCRS approach (left child, right sibling), because
// the children can be varying in number and that will be very hard to manage
struct parse_tree_node_t {
  grammar_symbol_t symbol;
  lexer_record_t record;

  parse_tree_node_t* left_child;
  parse_tree_node_t* right_sibling;
};

extern parse_tree_node_t* create_terminal_node(lexer_record_t lexer_record);
extern parse_tree_node_t* create_non_terminal_node(non_terminal_t nt);
extern void free_parse_tree(parse_tree_node_t* root);
