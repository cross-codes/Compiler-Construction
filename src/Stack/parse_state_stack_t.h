#pragma once

#include <stdbool.h>
#include "../Grammar/rule_t.h"
#include "../Parser/parse_tree_node_t.h"

#define MAX_STACK_SIZE 2048

typedef struct stack_element_t stack_element_t;
typedef struct parse_state_stack_t parse_state_stack_t;

struct stack_element_t {
  grammar_symbol_t symbol;
  parse_tree_node_t* tree_node;
};

struct parse_state_stack_t {
  stack_element_t stk[MAX_STACK_SIZE];
  int top;

  void (*push)(parse_state_stack_t* stk, stack_element_t element);
  stack_element_t (*pop)(parse_state_stack_t* stk);
  stack_element_t (*peek)(parse_state_stack_t* stk);
  bool (*empty)(parse_state_stack_t* stk);
};

extern parse_state_stack_t* new_stack();
extern void free_stack(parse_state_stack_t* stack);
