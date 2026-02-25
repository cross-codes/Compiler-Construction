#pragma once
#include <stdio.h>
#include "../defines.h"

typedef struct input_reader_t input_reader_t;

struct input_reader_t {
  // useless fucking slides
  FILE* src_file;
  char buffer[2][BUFFER_SIZE];
  int buffer_cnt[2];
  int buffer_status[2]; // 0: needs reload, 1: loaded
  short current_buffer;
  int fwd_idx;
  int lnn;

  /*
   * Reads the next character. This function does not skip whitespace or tabs
   *
   * Usage: CALL_NOARGS(ir, next_char)
   */
  char (*next_char)(struct input_reader_t* ir);

  /*
   * Retracts the pointers by the provided steps
   *
   * Usage: CALL(ir, retract, <amt>)
   */
  void (*retract)(struct input_reader_t* ir, int amt);

  /*
   * Frees all associated memory with the inputreader
   */
  void (*close)(struct input_reader_t* ir);
};

/*
 * Constructs a new double buffer instance
 */
input_reader_t* new_input_reader(FILE* fp);
