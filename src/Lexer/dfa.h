#pragma once
#include "../defines.h"

#include <stdint.h>

typedef struct dfa_t dfa_t;

struct dfa_t {
  uint32_t state_num;

  /*
   * Makes the DFA transition to a new state
   *
   * Usage: CALL(dfa, transition_to, state)
   */
  void (*go_to)(dfa_t* dfa, uint32_t state);
};

/*
 * Creates a new DFA instance, with state 0
 */
extern dfa_t* new_DFA();
