/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#pragma once

#include <string.h>
#include "defines.h"

// X-Macro to designate the equivalent of c++'s std::to_string method to the
// preprocessor
#define TOKEN_LIST(X) \
  X(TK_ASSIGNOP)      \
  X(TK_COMMENT)       \
  X(TK_FIELDID)       \
  X(TK_ID)            \
  X(TK_NUM)           \
  X(TK_RNUM)          \
  X(TK_FUNID)         \
  X(TK_RUID)          \
  X(TK_WITH)          \
  X(TK_PARAMETERS)    \
  X(TK_END)           \
  X(TK_WHILE)         \
  X(TK_UNION)         \
  X(TK_ENDUNION)      \
  X(TK_DEFINETYPE)    \
  X(TK_AS)            \
  X(TK_TYPE)          \
  X(TK_MAIN)          \
  X(TK_GLOBAL)        \
  X(TK_PARAMETER)     \
  X(TK_LIST)          \
  X(TK_SQL)           \
  X(TK_SQR)           \
  X(TK_INPUT)         \
  X(TK_OUTPUT)        \
  X(TK_INT)           \
  X(TK_REAL)          \
  X(TK_COMMA)         \
  X(TK_SEM)           \
  X(TK_COLON)         \
  X(TK_DOT)           \
  X(TK_ENDWHILE)      \
  X(TK_OP)            \
  X(TK_CL)            \
  X(TK_IF)            \
  X(TK_THEN)          \
  X(TK_ENDIF)         \
  X(TK_READ)          \
  X(TK_WRITE)         \
  X(TK_RETURN)        \
  X(TK_PLUS)          \
  X(TK_MINUS)         \
  X(TK_MUL)           \
  X(TK_DIV)           \
  X(TK_CALL)          \
  X(TK_RECORD)        \
  X(TK_ENDRECORD)     \
  X(TK_ELSE)          \
  X(TK_AND)           \
  X(TK_OR)            \
  X(TK_NOT)           \
  X(TK_LT)            \
  X(TK_LE)            \
  X(TK_EQ)            \
  X(TK_GT)            \
  X(TK_GE)            \
  X(TK_NE)            \
  X(TK_ERROR)         \
  X(TK_EOF)           \
  X(EPS)

typedef enum {
#define X(name) name,
  TOKEN_LIST(X)
#undef X
} token_t;

static const char* token_strings[] = {
#define X(name) #name,
    TOKEN_LIST(X)
#undef X
};

#define TOKEN_TO_STRING(type) token_strings[type]

token_t str_to_token(const char* str);
