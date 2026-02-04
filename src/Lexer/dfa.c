#include "dfa.h"
#include <stdlib.h>

static void transition_to(dfa_t* dfa, uint32_t state) {
  dfa->state_num = state;
}

dfa_t* new_DFA() {
  dfa_t* dfa     = (dfa_t*)malloc(sizeof(dfa_t));
  dfa->state_num = 0;
  dfa->go_to     = transition_to;
  return dfa;
}
