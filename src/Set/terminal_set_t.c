#include "terminal_set_t.h"
#include <stdlib.h>
#include <string.h>

static void add(terminal_set_t* self, int idx) {
  self->contains[idx] = true;
}

static void remove(terminal_set_t* self, int idx) {
  self->contains[idx] = false;
}

static void call_destructor(terminal_set_t* self) {
  free(self);
}

terminal_set_t* new_terminal_set() {
  terminal_set_t* set = (terminal_set_t*)malloc(sizeof(terminal_set_t));
  memset(set->contains, 0x00, NUM_TERMINALS);

  set->add             = add;
  set->remove          = remove;
  set->call_destructor = call_destructor;
  return set;
}
