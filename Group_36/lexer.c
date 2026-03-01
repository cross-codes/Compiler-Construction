/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#include "lexer.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#define ERROR_STATE 69

char ERROR_MSG[ERROR_BUF_MAX_SIZE];

// Iterates through the entire source file, printing each valid token's metadata to the specified output.
void dump_tokenized_file(lexer_t* lx, FILE* file) {
  while (true) {
    token_t token = CALL(lx, next_token, file);
    if (token == TK_EOF) {
      break;
    } else if (token != TK_ERROR) {
      fprintf(file, "Line no. %d\t Lexeme %s\t Token %s\n", lx->reader->lnn,
              lx->curr_lxm, TOKEN_TO_STRING(token));
    }
  }
}

// Formats and stores a descriptive lexical error message with the current line number.
void log_error(lexer_t* lx, const char* fmt, ...) {
  char detail_buffer[256];
  va_list args;
  va_start(args, fmt);
  vsnprintf(detail_buffer, sizeof(detail_buffer), fmt, args);
  va_end(args);

  snprintf(ERROR_MSG, sizeof(ERROR_MSG), "[LEXICAL ERROR, line number %d]: %s",
           lx->reader->lnn, detail_buffer);
}

// Returns the next token after consuming appropriate characters
token_t next_token(lexer_t* lx, FILE* err_file) {
  int lex_len        = 0;
  lx->dfa->state_num = 0;
  lx->curr_lxm[0]    = '\0';

  while (true) {
    int c;
    switch (lx->dfa->state_num) {
      case 0:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == EOF)
          return TK_EOF;

        if (c == ' ' || c == '\t') {
          continue;
        } else if (c == '[') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 1);
          continue;
        } else if (c == '<') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 24);
          continue;
        } else if (c == 'a' || (c >= 'e' && c <= 'z')) {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 35);
          continue;
        } else if (c >= 'b' && c <= 'd') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 37);
          continue;
        } else if (c >= '0' && c <= '9') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 41);
          continue;
        } else if (c == '\n') {
          CALL(lx->dfa, go_to, 58);
          continue;
        } else if (c == '%') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 23);
          continue;
        } else if (c == '=') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 19);
          continue;
        } else if (c == '~') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 34);
          continue;
        } else if (c == '_') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 51);
          continue;
        } else if (c == ']') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 2);
          continue;
        } else if (c == ',') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 3);
          continue;
        } else if (c == ';') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 4);
          continue;
        } else if (c == ':') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 5);
          continue;
        } else if (c == '.') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 6);
          continue;
        } else if (c == '(') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 7);
          continue;
        } else if (c == ')') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 8);
          continue;
        } else if (c == '+') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 9);
          continue;
        } else if (c == '-') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 10);
          continue;
        } else if (c == '*') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 11);
          continue;
        } else if (c == '/') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 12);
          continue;
        } else if (c == '#') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 55);
          continue;
        } else if (c == '>') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 31);
          continue;
        } else if (c == '&') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 13);
          continue;
        } else if (c == '@') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 16);
          continue;
        } else if (c == '!') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 21);
          continue;
        } else {
          log_error(lx, "Unknown character: %c", c);
          CALL(lx->dfa, go_to, ERROR_STATE);
          continue;
        }

      case 1:
        return TK_SQL;

      case 2:
        return TK_SQR;

      case 3:
        return TK_COMMA;

      case 4:
        return TK_SEM;

      case 5:
        return TK_COLON;

      case 6:
        return TK_DOT;

      case 7:
        return TK_OP;

      case 8:
        return TK_CL;

      case 9:
        return TK_PLUS;

      case 10:
        return TK_MINUS;

      case 11:
        return TK_MUL;

      case 12:
        return TK_DIV;

      case 13:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == '&') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 14);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 14:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == '&') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 15);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 15:
        return TK_AND;

      case 16:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == '@') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 17);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 17:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == '@') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 18);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }
      case 18:
        return TK_OR;

      case 19:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == '=') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 20);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 20:
        return TK_EQ;

      case 21:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == '=') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 22);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 22:
        return TK_NE;

      case 23:
        while ((c = CALL_NOARGS(lx->reader, next_char)) != EOF && c != '\n') {
        }

        if (c == '\n') {
          CALL(lx->reader, retract, 1);
        }

        CALL(lx->dfa, go_to, 0);
        return TK_COMMENT;

      case 24:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == '-') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 25);
          continue;
        } else if (c == '=') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 29);
          continue;
        } else {
          CALL(lx->dfa, go_to, 30);
          continue;
        }

      case 25:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == '-') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 26);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 26:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == '-') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 27);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 27:
        return TK_ASSIGNOP;

        // case 28 removed after updating DFA

      case 29:
        return TK_LE;

      case 30:
        CALL(lx->reader, retract, 1);
        return TK_LT;

      case 31:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == '=') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 32);
          continue;
        } else {
          CALL(lx->dfa, go_to, 33);
          continue;
        }

      case 32:
        return TK_GE;

      case 33:
        CALL(lx->reader, retract, 1);
        return TK_GT;

      case 34:
        return TK_NOT;

      case 35:
        c = CALL_NOARGS(lx->reader, next_char);
        if (isalpha(c)) {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 35);
          continue;
        } else {
          CALL(lx->dfa, go_to, 36);
          continue;
        }

      case 36:
        CALL(lx->reader, retract, 1);
        symbol_table_entry_t* entry =
            CALL(lx->st, lookup_or_insert, lx->curr_lxm, TK_FIELDID,
                 lx->reader->lnn);
        return entry->token;

      case 37:
        c = CALL_NOARGS(lx->reader, next_char);
        if (isalpha(c)) {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 35);
          continue;
        } else if (c >= '2' && c <= '7') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 38);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->dfa, go_to, 36);
          continue;
        }

      case 38:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c >= 'b' && c <= 'd') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 38);
          continue;
        } else if (c >= '2' && c <= '7') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 40);
          continue;
        } else {
          CALL(lx->dfa, go_to, 39);
          continue;
        }

      case 39:
        CALL(lx->reader, retract, 1);
        if (lex_len <= 20) {
          return TK_ID;
        } else {
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Lexeme length exceeds allowed limit of 20 %s",
                    lx->curr_lxm);
          continue;
        }

      case 40:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c >= '2' && c <= '7') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 40);
          continue;
        } else {
          CALL(lx->dfa, go_to, 39);
          continue;
        }

      case 41:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c >= '0' && c <= '9') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 41);
          continue;
        } else if (c == '.') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 43);
          continue;
        } else {
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, 42);
          continue;
        }

      case 42:
        return TK_NUM;

      case 43:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c >= '0' && c <= '9') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 44);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 44:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c >= '0' && c <= '9') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 45);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 45:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == 'E') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 47);
          continue;
        } else {
          CALL(lx->dfa, go_to, 46);
          continue;
        }

      case 46:
        CALL(lx->reader, retract, 1);
        return TK_RNUM;

      case 47:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c >= '0' && c <= '9') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 48);
          continue;
        } else if (c == '+' || c == '-') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 50);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 48:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c >= '0' && c <= '9') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 49);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 49:
        return TK_RNUM;

      case 50:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c >= '0' && c <= '9') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 48);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 51:
        c = CALL_NOARGS(lx->reader, next_char);
        if (isalpha(c)) {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 52);
          continue;
        } else {
          /* lx->curr_lxm[lex_len++] = c; */
          /* lx->curr_lxm[lex_len]   = '\0'; */
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 52:
        c = CALL_NOARGS(lx->reader, next_char);
        if (isalpha(c)) {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 52);
          continue;
        } else if (isdigit(c)) {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 53);
          continue;
        } else {
          CALL(lx->dfa, go_to, 54);
          continue;
        }

      case 53:
        c = CALL_NOARGS(lx->reader, next_char);
        if (isdigit(c)) {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 53);
          continue;
        } else {
          CALL(lx->dfa, go_to, 54);
          continue;
        }

      case 54:
        CALL(lx->reader, retract, 1);
        if (lex_len <= 30) {
          symbol_table_entry_t* entry =
              CALL(lx->st, lookup_or_insert, lx->curr_lxm, TK_FUNID,
                   lx->reader->lnn);
          return entry->token;
        } else {
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Lexeme exceeds allowed length limit of 30 %s",
                    lx->curr_lxm);
          continue;
        }

      case 55:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c >= 'a' && c <= 'z') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 56);
          continue;
        } else {
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, ERROR_STATE);
          log_error(lx, "Invalid lexeme: %s", lx->curr_lxm);
          continue;
        }

      case 56:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c >= 'a' && c <= 'z') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 56);
          continue;
        } else {
          CALL(lx->dfa, go_to, 57);
          continue;
        }

      case 57:
        CALL(lx->reader, retract, 1);
        return TK_RUID;

      case 58:
        lx->reader->lnn++;
        lx->dfa->state_num = 0;
        continue;

      case ERROR_STATE:
        if (err_file != NULL) {
          fprintf(err_file, "%s\n", ERROR_MSG);
        }
        return TK_ERROR;

      default:
        __builtin_trap();
    }
  }
}

// Returns the next lexer record instead of just token. This is used by the parser
lexer_record_t next_record(lexer_t* lx) {
  token_t token;
  lexer_record_t record;

  while (true) {
    token = CALL(lx, next_token, stderr);

    if (token == TK_EOF) {
      record.lexeme   = strdup("EOF");
      record.line_num = lx->reader->lnn;
      record.token    = TK_EOF;
      return record;
    }

    if (token == TK_COMMENT) {
      continue;
    }

    if (token == TK_ERROR) {
      continue;
    }

    record.lexeme   = strdup(lx->curr_lxm);
    record.line_num = lx->reader->lnn;
    record.token    = token;

    return record;
  }
}

lexer_t* new_lexer(input_reader_t* reader, symbol_table_t* st, dfa_t* dfa) {
  lexer_t* lexer             = (lexer_t*)malloc(sizeof(lexer_t));

  lexer->reader              = reader;
  lexer->st                  = st;
  lexer->dfa                 = dfa;

  lexer->dump_tokenized_file = dump_tokenized_file;
  lexer->next_token          = next_token;
  lexer->next_record         = next_record;

  return lexer;
}
