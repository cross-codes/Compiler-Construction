/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "defines.h"
#include "lexerDef.h"
#include "tokens.h"

// HASHING ALGORITHM --------------------

// CRC32 hash algorithm
uint32_t hash(const char* str);

// --------------------------------------

// TYPEDEFS -----------------------------

typedef token_t terminal_t;
typedef int non_terminal_t;
typedef struct grammar_symbol_t grammar_symbol_t;
typedef struct grammar_rule_t grammar_rule_t;
typedef struct parse_tree_node_t parse_tree_node_t;
typedef struct terminal_set_t terminal_set_t;
typedef enum symbol_type_t { NON_TERMINAL, TERMINAL } symbol_type_t;

// --------------------------------------

// GRAMMAR-SYMBOL -----------------------

// This is a structure to represent what a grammar symbol looks like
// A grammar symbol could be a non terminal or a terminal
// Terminals are always tokens in the context of this parser, so they are
// typedefd
struct grammar_symbol_t {
  symbol_type_t symbol_type;  // Can be NON_TERMINAL or TERMINAL
  union {
    terminal_t terminal;
    non_terminal_t non_terminal;
  };  // UNION for one of each type
};

// --------------------------------------

// PARSE-TREE-NODE ----------------------
// Abstract representation of a tree node using a fixed-size array for chuildren
struct parse_tree_node_t {
  grammar_symbol_t symbol;
  lexer_record_t record;

  int num_children;
  parse_tree_node_t* children[MAXIMUM_SYMBOLS_PER_RULE];
};

extern parse_tree_node_t* create_terminal_node(lexer_record_t lexer_record);
extern parse_tree_node_t* create_non_terminal_node(non_terminal_t nt);
extern void free_parse_tree(parse_tree_node_t* root);

// --------------------------------------

// GRAMMAR-RULE -------------------------

// Struct for representing a production rule
// The body is once again fixed size (10), and this is verified to be safe for
// the current grammar atleast
struct grammar_rule_t {
  int rule_number;  // 0 based -indexing for debugging
  non_terminal_t non_terminal_symbol;
  size_t body_length;  // number of terms in the RHS
  grammar_symbol_t
      body[MAXIMUM_SYMBOLS_PER_RULE];  // All of the terms in the RHJS
};

// --------------------------------------

// SET FOR TERMINALS --------------------

// Abstract representation of a set of terminals
// Since the number of terminals and non-terminals is fixed, we are using
// an array based constant lookup
struct terminal_set_t {
  bool contains[NUM_TERMINALS];

  /*
   * Add element to set (mark true in respective position)
   *
   * Usage: CALL(set, add, idx);
   */
  void (*add)(terminal_set_t* self, int idx);

  /*
   * Remove element from set (mark false in respective position)
   *
   * Usage: CALL(set, remove, idx);
   */
  void (*remove)(terminal_set_t* self, int idx);

  /*
   * Free all associated memory
   *
   * Usage: CALL_NOARGS(set, call_destructor);
   */
  void (*call_destructor)(terminal_set_t* self);
};

extern terminal_set_t* new_terminal_set();

// --------------------------------------

// STACK ADT ----------------------------

typedef struct stack_element_t stack_element_t;
typedef struct stack_t parse_stack_t;

// Stack stores pairs of the form (symbol, tree_node)
struct stack_element_t {
  grammar_symbol_t symbol;
  parse_tree_node_t* tree_node;
};

// Stack implemented using a fixed size array
struct stack_t {
  stack_element_t stk[MAX_STACK_SIZE];
  int top_idx;

  /*
   * Pushes element onto the stack. This function is unsafe (no bounds check)
   * A pointer to the struct is ineligible ; a full struct is needed
   *
   * Usage: CALL(stk, push, element);
   */
  void (*push)(parse_stack_t* self, stack_element_t element);

  /*
   * Pops element off the stack. This function is unsafe (no bounds check)
   *
   * Usage: CALL_NOARGS(stk, pop);
   */
  stack_element_t (*pop)(parse_stack_t* self);

  /*
   * Peeks element on top of the stack. This function is unsafe (no bounds
   * check)
   *
   * Usage: CALL_NOARGS(stk, top);
   */
  stack_element_t (*top)(parse_stack_t* self);

  /*
   * Checks if the stack is empty. This function is unsafe (no bounds check)
   *
   * Usage: CALL_NOARGS(stk, empty);
   */
  bool (*empty)(parse_stack_t* self);
};

extern parse_stack_t* new_stack();
extern void free_stack(parse_stack_t* stack);

// -------------------------------------
