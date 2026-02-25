#include "tokens.h"

token_t str_to_token(const char* str) {
  for (int i = 0; i < NUM_TERMINALS; i++) {
    if (strcmp(token_strings[i], str) == 0)
      return (token_t)i;
  }
  return TK_ERROR;
}
