#pragma once

#include "../Tokens/tokens.h"

typedef struct lexer_record_t lexer_record_t;

struct lexer_record_t {
  token_t token;
  const char* lexeme;
  int line_num;
};
