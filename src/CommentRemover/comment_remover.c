#include "comment_remover.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

static bool is_comment(const char* line) {
  int i = 0;

  while (line[i] != '\0' && isspace((unsigned char)line[i])) {
    i++;
  }

  if (line[i] == '%') {
    return true;
  }

  return false;
}

void remove_comments(FILE* src, FILE* dst) {
  if (src == NULL) {
    return;
  }

  char line[4096];

  while (true) {
    if (fgets(line, sizeof(line), src) == NULL) {
      break;
    }

    if (is_comment(line)) {
      continue;
    }

    fputs(line, stdout);

    if (dst != NULL) {
      fputs(line, dst);
    }
  }
}