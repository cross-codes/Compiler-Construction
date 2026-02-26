/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#include "tokens.h"

token_t str_to_token(const char* str) {
  for (int i = 0; i < NUM_TERMINALS; i++) {
    if (strcmp(token_strings[i], str) == 0)
      return (token_t)i;
  }
  return TK_ERROR;
}
