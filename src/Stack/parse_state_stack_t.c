#include "parse_state_stack_t.h"
#include <stdio.h>
#include <stdlib.h>

static void stack_push(parse_state_stack_t* self, stack_element_t element) {
  self->stk[++self->top] = element;
}

static stack_element_t stack_pop(parse_state_stack_t* self) {
  stack_element_t element = self->stk[self->top--];
  return element;
}

static stack_element_t stack_peek(parse_state_stack_t* self) {
  return self->stk[self->top];
}

static bool stack_empty(parse_state_stack_t* self) {
  return self->top == -1;
}

parse_state_stack_t* new_stack() {
  parse_state_stack_t* stack =
      (parse_state_stack_t*)malloc(sizeof(parse_state_stack_t));

  stack->top   = -1;
  stack->push  = stack_push;
  stack->pop   = stack_pop;
  stack->peek  = stack_peek;
  stack->empty = stack_empty;

  return stack;
}

void free_stack(parse_state_stack_t* stk) {
  free(stk);
}
