#include "parse_tree_node_t.h"
#include <stdio.h>
#include <stdlib.h>

parse_tree_node_t* create_non_terminal_node(non_terminal_t nt) {
  parse_tree_node_t* node =
      (parse_tree_node_t*)malloc(sizeof(parse_tree_node_t));

  node->symbol.symbol_type  = NON_TERMINAL;
  node->symbol.non_terminal = nt;
  node->first_child = node->next_sibling = NULL;

  return node;
}

parse_tree_node_t* create_terminal_node(lexer_record_t lexer_record) {
  parse_tree_node_t* node =
      (parse_tree_node_t*)malloc(sizeof(parse_tree_node_t));

  node->symbol.symbol_type = TERMINAL;
  node->symbol.terminal    = lexer_record.token;
  node->record             = lexer_record;

  node->first_child = node->next_sibling = NULL;

  return node;
}

void free_parse_tree(parse_tree_node_t* root) {
  if (root == NULL) {
    return;
  }

  free_parse_tree(root->first_child);
  free_parse_tree(root->next_sibling);

  free(root);
}
