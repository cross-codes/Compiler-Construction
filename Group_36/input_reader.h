/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#include <stdio.h>
#include "defines.h"

typedef struct input_reader_t input_reader_t;

struct input_reader_t {
  FILE* src_file;
  char buffer[2][BUFFER_SIZE];
  int buffer_cnt[2];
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
