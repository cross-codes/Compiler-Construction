/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#include "input_reader.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

// Fills a specific buffer from the source file and updates its character count.
static int load(input_reader_t* ir, int bufIndex) {
  if (ir->src_file == NULL)
    return 0;

  int n = fread(ir->buffer[bufIndex], 1, BUFFER_SIZE, ir->src_file);
  ir->buffer_cnt[bufIndex] = n;
  return n;
}

// Retrieves the next character, automatically swapping and reloading buffers as needed.
static int next(input_reader_t* ir) {
  if (ir->fwd_idx >= ir->buffer_cnt[ir->current_buffer]) {
    if (ir->buffer_cnt[ir->current_buffer] < BUFFER_SIZE) {
      ir->fwd_idx++;
      return EOF;
    }

    ir->current_buffer  = 1 - ir->current_buffer;
    ir->fwd_idx         = 0;

    int finished_buffer = 1 - ir->current_buffer;
    load(ir, finished_buffer);

    if (ir->buffer_cnt[ir->current_buffer] == 0) {
      ir->fwd_idx++;
      return EOF;
    }
  }

  return (unsigned char)ir->buffer[ir->current_buffer][ir->fwd_idx++];
}

// Returning int here might break code everywhere
static int next_char(input_reader_t* ir) {
  int c = next(ir);

  if (c == EOF) {
    return EOF;
  }

  return (char)c;
}

// Moves the forward pointer backward by a specified amount, crossing buffer boundaries if necessary.
static void ret(input_reader_t* ir, int amt) {
  for (int i = 0; i < amt; i++) {
    if (ir->fwd_idx == 0) {
      ir->current_buffer = 1 - ir->current_buffer;
      ir->fwd_idx        = BUFFER_SIZE;
    }
    ir->fwd_idx--;
  }
}

static void close(input_reader_t* ir) {
  free(ir);
}

input_reader_t* new_input_reader(FILE* fp) {
  input_reader_t* ir = calloc(1, sizeof(input_reader_t));

  ir->src_file       = fp;
  ir->current_buffer = 0;
  ir->fwd_idx        = 0;
  ir->lnn            = 1;

  ir->next_char      = next_char;
  ir->retract        = ret;
  ir->close          = close;

  load(ir, 0);
  load(ir, 1);

  return ir;
}
