#pragma once
#include <stdbool.h>
#include "../defines.h"

typedef struct terminal_set_t terminal_set_t;

struct terminal_set_t {
  bool contains[NUM_TERMINALS];

  void (*add)(terminal_set_t* set, int idx);
  void (*remove)(terminal_set_t* set, int idx);
  void (*call_destructor)(terminal_set_t* set);
};

extern terminal_set_t* new_terminal_set();
