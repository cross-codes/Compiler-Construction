#include "comment_remover.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

void remove_comments(input_reader_t *ir, FILE *dst) {
  char c;
  while ((c = CALL_NOARGS(ir, next_char)) != EOF) {
    if (c == '%') {
      while ((c = CALL_NOARGS(ir, next_char)) != '\n' && c != EOF) {
        continue;
      }
      if (c == EOF) {
        return;
      }
    }
    fprintf(dst, "%c", c);
  }
}
