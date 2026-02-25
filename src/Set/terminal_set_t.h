#pragma once
#include <stdbool.h>
#include "../defines.h"

typedef struct terminal_set_t terminal_set_t;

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
