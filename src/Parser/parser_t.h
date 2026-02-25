#pragma once

#include "../Grammar/grammar_t.h"
#include "../Lexer/lexer_t.h"
#include "../ParseTable/parse_table_t.h"
#include "../ParseTree/parse_tree_node_t.h"
#include "../Stack/parse_stack_t.h"

typedef struct parser_t parser_t;

// Abstract representation of the parser. Contains the grammar, the table and
// the lexer for all functionality
struct parser_t {
  grammar_t* grammar;
  parse_table_t* table;
  lexer_t* lexer;

  int last_line_reported;  // This is to prevent same line errors in panic mode
  bool error_detected;  // For checking if the grammar is syntactically correct

  /*
   * Returns the root of the parse tree
   *
   * Usage: CALL_NOARGS(parser, parse)
   */
  parse_tree_node_t* (*parse_grammar)(parser_t* self);

  /*
   * Prints the nodes of a tree in an inorder walk into a file
   *
   * Usage: CALL(parser, inorder_walk, nt_id, token)
   */
  void (*inorder_walk)(parser_t* self, parse_tree_node_t* root, FILE* fp);

  /*
   * Frees all memory
   *
   * Usage: CALL_NOARGS(parser, call_destructor)
   */
  void (*call_destructor)(parser_t* self);
};

parser_t* new_parser(grammar_t* g, parse_table_t* pt, lexer_t* lex);
