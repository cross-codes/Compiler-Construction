#include "lexer_t.h"
#include <stdbool.h>
#include <stdlib.h>

#define ERROR_STATE 69

void dumpf(lexer_t* lx, FILE* file) {
  while (true) {
    token_t token = CALL_NOARGS(lx, next_token);
    if (token == TK_EOF) {
      break;
    } else if (token != TK_ERROR) {
      fprintf(file, "Line number: %d\t Lexeme: %s\t Token: %s\n",
              lx->reader->lnn, lx->curr_lxm, TOKEN_TO_STRING(token));
    }
  }
}

token_t next_token(lexer_t* lx) {
  int lex_len        = 0;
  lx->dfa->state_num = 0;
  lx->curr_lxm[0]    = '\0';

  while (true) {
    char c;
    switch (lx->dfa->state_num) {
      case 0:
        c = CALL_NOARGS(lx->reader, next_char);
        if (c == EOF)
          return TK_EOF;

        if (c == '[') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 1);
          continue;
        } else if (c == '<') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 24);
          continue;
        }
        //[AKSHAJ] you need to add all the first choices here before going on to
        // your branches in an else-if fashion, like how I did for the '<'

        fprintf(stderr,
                "The tokenization process is over! Don't panic if you are "
                "seeing this, I need to handle this later sorry! You can check "
                "the output file in the meantime tho : %d",
                c);
        return TK_ERROR;

      case 1:
        return TK_SQL;

      case 2:

      case 3:

      case 4:

      case 5:

      case 6:

      case 7:

      case 8:

      case 9:

      case 10:

      case 11:

      case 12:

      case 13:

      case 14:

      case 15:

      case 16:

      case 17:

      case 18:

      case 19:

      case 20:

      case 21:

      case 22:

      case 23:

      case 24:
        //[AKSHAJ] First read the next character
        c = CALL_NOARGS(lx->reader, next_char);
        //[AKSHAJ] This is the first branch
        if (c == '-') {
          //[AKSHAJ] These first two lines are always common, because we need to
          // keep track of the lexeme we're building so far.
          // You could use lex_len to restrict the sizes too like in TK_FUNID or
          // whatever the fuck (oop ftw!!!)
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          //[AKSHAJ] This is how you make the DFA inside the lexer move to
          // another state
          CALL(lx->dfa, go_to, 25);
          continue;
        } /*[AKSHAJ] then another branch hehe */ else if (c == '=') {
          lx->curr_lxm[lex_len++] = c;
          lx->curr_lxm[lex_len]   = '\0';
          CALL(lx->dfa, go_to, 29);
          continue;
        } /*[AKSHAJ] this is how we handle 'other' */ else {
          //[AKSHAJ] See how we took care of retracting case?? (oop ftw!!!)
          CALL(lx->reader, retract, 1);
          CALL(lx->dfa, go_to, 30);
          continue;
        }

      case 25:

      case 26:

      case 27:

      case 28:

      case 29:

      case 30:
        return TK_LT;

      case 31:

      case 32:

      case 33:

      case 34:

      case 35:

      case 36:

      case 37:

      case 38:

      case 39:

      case 40:

      case 41:

      case 42:

      case 43:

      case 44:

      case 45:

      case 46:

      case 47:

      case 48:

      case 49:

      case 50:

      case 51:

      case 52:

      case 53:

      case 54:

      case 55:

      case 56:

      case 57:

      case 58:

      case 59:

      case ERROR_STATE:
        //[AKSHAJ] The custom ERROR state, that also prints the error
        fprintf(stderr, "[ERROR]: Line number: %d, lexeme: %s\n",
                lx->reader->lnn, lx->curr_lxm);
        return TK_ERROR;

      default:
        __builtin_trap();
    }
  }
}

lexer_t* new_lexer(input_reader_t* reader, symbol_table_t* st, dfa_t* dfa) {
  lexer_t* lexer             = (lexer_t*)malloc(sizeof(lexer_t));

  lexer->reader              = reader;
  lexer->st                  = st;
  lexer->dfa                 = dfa;

  lexer->dump_tokenized_file = dumpf;
  lexer->next_token          = next_token;

  return lexer;
}
