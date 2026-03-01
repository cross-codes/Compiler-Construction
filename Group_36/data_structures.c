/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#include "data_structures.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// HASHING ALGORITHM --------------------

uint32_t hash(const char* str) {
  unsigned int byte, crc, mask;
  int i = 0, j;
  crc   = 0xFFFFFFFF;
  while (str[i] != 0) {
    byte = str[i];
    crc  = crc ^ byte;
    for (j = 7; j >= 0; j--) {
      mask = -(crc & 1);
      crc  = (crc >> 1) ^ (0xEDB88320 & mask);
    }
    i = i + 1;
  }
  return ~crc;
}

// --------------------------------------

// PARSE-TREE-NODE ----------------------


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

// -------------------------------------

// SET FOR TERMINALS --------------------

static void set_add(terminal_set_t* self, int idx) {
  self->contains[idx] = true;
}

static void set_remove(terminal_set_t* self, int idx) {
  self->contains[idx] = false;
}

static void call_destructor(terminal_set_t* self) {
  free(self);
}

terminal_set_t* new_terminal_set() {
  terminal_set_t* set = (terminal_set_t*)malloc(sizeof(terminal_set_t));
  memset(set->contains, 0x00, NUM_TERMINALS);

  set->add             = set_add;
  set->remove          = set_remove;
  set->call_destructor = call_destructor;
  return set;
}


// --------------------------------------

// STACK ADT ----------------------------

static void stack_push(parse_stack_t* self, stack_element_t element) {
  self->stk[++self->top_idx] = element;
}

static stack_element_t stack_pop(parse_stack_t* self) {
  stack_element_t element = self->stk[self->top_idx--];
  return element;
}

static stack_element_t stack_peek(parse_stack_t* self) {
  return self->stk[self->top_idx];
}

static bool stack_empty(parse_stack_t* self) {
  return self->top_idx == -1;
}

parse_stack_t* new_stack() {
  parse_stack_t* stack = (parse_stack_t*)malloc(sizeof(parse_stack_t));

  stack->top_idx       = -1;
  stack->push          = stack_push;
  stack->pop           = stack_pop;
  stack->top           = stack_peek;
  stack->empty         = stack_empty;

  return stack;
}

void free_stack(parse_stack_t* self) {
  free(self);
}

// -------------------------------------
