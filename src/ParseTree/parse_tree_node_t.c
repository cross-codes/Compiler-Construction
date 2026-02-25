#include "parse_tree_node_t.h"
#include <stdio.h>
#include <stdlib.h>

parse_tree_node_t* create_non_terminal_node(non_terminal_t nt) {
  parse_tree_node_t* node =
      (parse_tree_node_t*)malloc(sizeof(parse_tree_node_t));

  node->symbol.symbol_type  = NON_TERMINAL;
  node->symbol.non_terminal = nt;
  node->num_children        = 0;

  for (int i = 0; i < MAXIMUM_SYMBOLS_PER_RULE; i++) {
    node->children[i] = NULL;
  }

  return node;
}

parse_tree_node_t* create_terminal_node(lexer_record_t lexer_record) {
  parse_tree_node_t* node =
      (parse_tree_node_t*)malloc(sizeof(parse_tree_node_t));

  node->symbol.symbol_type = TERMINAL;
  node->symbol.terminal    = lexer_record.token;
  node->record             = lexer_record;
  node->num_children       = 0;

  for (int i = 0; i < MAXIMUM_SYMBOLS_PER_RULE; i++) {
    node->children[i] = NULL;
  }

  return node;
}

void free_parse_tree(parse_tree_node_t* root) {
  if (root == NULL) {
    return;
  }

  for (int i = 0; i < root->num_children; i++) {
    free_parse_tree(root->children[i]);
  }

  free(root);
}
