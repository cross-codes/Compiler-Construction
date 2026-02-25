#pragma once

#include <stdbool.h>
#include "../Grammar/rule_t.h"
#include "../ParseTree/parse_tree_node_t.h"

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
   * Peeks element on top of the stack. This function is unsafe (no bounds check)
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
