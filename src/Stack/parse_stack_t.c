#include "parse_stack_t.h"
#include <stdio.h>
#include <stdlib.h>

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
  parse_stack_t* stack =
      (parse_stack_t*)malloc(sizeof(parse_stack_t));

  stack->top_idx   = -1;
  stack->push  = stack_push;
  stack->pop   = stack_pop;
  stack->top  = stack_peek;
  stack->empty = stack_empty;

  return stack;
}

void free_stack(parse_stack_t* self) {
  free(self);
}
