#include "comment_remover.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

static void write_char(FILE* dst, char c) {
  fputc(c, stdout);
  if (dst != NULL) {
    fputc(c, dst);
  }
}

static void write_buf(FILE* dst, const char* buf, int len) {
  for (int i = 0; i < len; i++) {
    write_char(dst, buf[i]);
  }
}

void remove_comments(input_reader_t* ir, FILE* dst) {
  if (ir == NULL) {
    return;
  }

  bool at_line_start = true;

  // Buffer leading whitespace until we know whether it's a comment line or not
  char prefix[4096];
  int pre_len = 0;

  while (true) {
    char c = CALL_NOARGS(ir, next_char);
    if (c == EOF) {
      // If file ends after some leading whitespace, print it (rare edge case)
      if (at_line_start && pre_len > 0) {
        write_buf(dst, prefix, pre_len);
      }
      break;
    }

    if (at_line_start) {
      // Collect leading whitespace
      if (c == ' ' || c == '\t' || c == '\r') {
        if (pre_len < (int)sizeof(prefix)) {
          prefix[pre_len++] = c;
        } else {
          // If prefix buffer fills, just flush what we have
          write_buf(dst, prefix, pre_len);
          pre_len = 0;
          prefix[pre_len++] = c;
        }
        continue;
      }

      // Blank line: print prefix + newline
      if (c == '\n') {
        if (pre_len > 0) {
          write_buf(dst, prefix, pre_len);
          pre_len = 0;
        }
        write_char(dst, c);
        at_line_start = true;
        continue;
      }

      // First non-whitespace char decides comment or not
      if (c == '%') {
        // Discard prefix; skip until newline/EOF
        pre_len = 0;

        while (true) {
          c = CALL_NOARGS(ir, next_char);
          if (c == EOF) {
            return;
          }
          if (c == '\n') {
            // Do NOT print newline for comment line (line removed)
            at_line_start = true;
            break;
          }
        }
        continue;
      }

      // Not a comment line: print prefix + this char, then continue normally
      if (pre_len > 0) {
        write_buf(dst, prefix, pre_len);
        pre_len = 0;
      }
      write_char(dst, c);
      at_line_start = false;
      continue;
    }

    // Normal mode (middle of a line)
    write_char(dst, c);
    if (c == '\n') {
      at_line_start = true;
      pre_len = 0;
    }
  }
}