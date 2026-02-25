#include "terminal_set_t.h"
#include <stdlib.h>
#include <string.h>

void add(terminal_set_t* set, int idx) {
  set->contains[idx] = true;
}

void remove(terminal_set_t* set, int idx) {
  set->contains[idx] = false;
}

void call_destructor(terminal_set_t* set) {
  free(set);
}

terminal_set_t* new_terminal_set() {
  terminal_set_t* set = (terminal_set_t*)malloc(sizeof(terminal_set_t));
  memset(set->contains, 0x00, NUM_TERMINALS);

  set->add             = add;
  set->remove          = remove;
  set->call_destructor = call_destructor;
  return set;
}
