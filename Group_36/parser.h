/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#pragma once

#include "parserDef.h"
#include "tokens.h"

#include "lexer.h"
#include "data_structures.h"

#define PARSE_ERR -200
#define PARSE_SYN -1

typedef struct parse_table_t parse_table_t;
typedef struct parser_t parser_t;

// PARSE-TABLE -------------------------

// Abstract representation of the parse table from scratch
struct parse_table_t {
  int** table;         // The table itself
  grammar_t* grammar;  // Abstract view of grammar

  // Added some keywords, but might be too aggressive
  token_t sych_list[11];
  int sych_list_size;

  /*
   * Builds the parse table using all the production rules
   *
   * Usage: CALL_NOARGS(pt, build)
   */
  void (*build)(parse_table_t* self, token_t sychList[], int sychListSz);

  /*
   * Obtain the rule in the parse table (or error/syn) for that row and col
   *
   * Usage: CALL(pt, get_rule, nt_id, token)
   */
  int (*get_rule)(parse_table_t* self, int nt_id, token_t token);

  /*
   * Frees all allocated memory
   *
   * Usage: CALL_NOARGS(pt, call_destructor)
   */
  void (*call_destructor)(parse_table_t* self);
};

parse_table_t* new_parse_table(grammar_t* grammar);

// -------------------------------------

// PARSER ------------------------------

// Abstract representation of the parser. Contains the grammar, the table and
// the lexer for all functionality
struct parser_t {
  grammar_t* grammar;
  parse_table_t* table;
  lexer_t* lexer;

  int prev_error_line;  // This is to prevent same line errors in panic mode
  bool error;  // For checking if the grammar is syntactically correct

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

parser_t* new_parser(grammar_t* grammar, parse_table_t* pt, lexer_t* lex);

// -------------------------------------
