/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#pragma once
#include "defines.h"
#include "tokens.h"

#include <stdint.h>
#include <stdio.h>

typedef struct lexer_record_t lexer_record_t;
typedef struct symbol_table_t symbol_table_t;
typedef struct symbol_table_entry_t symbol_table_entry_t;

// DFA ---------------------------------

typedef struct dfa_t dfa_t;

struct dfa_t {
  uint32_t state_num;

  /*
   * Makes the DFA transition to a new state
   *
   * Usage: CALL(dfa, transition_to, state)
   */
  void (*go_to)(dfa_t* dfa, uint32_t state);
};

/*
 * Creates a new DFA instance, with state 0
 */
extern dfa_t* new_DFA();

// -------------------------------------

// LEXER-RECORD ------------------------

struct lexer_record_t {
  token_t token;
  const char* lexeme;
  int line_num;
};

// -------------------------------------

// SYMBOL-TABLE-ENTRIES ----------------

// Abstract representation of an entry in the symbol table
struct symbol_table_entry_t {
  char* lexeme;                       // The built up lexeme
  token_t token;                      // The associated token
  int lnn;                            // The line number
  struct symbol_table_entry_t* next;  // Hash collision chaining
};

// -------------------------------------

// SYMBOL-TABLE ------------------------

struct symbol_table_t {
  symbol_table_entry_t* buckets[SYMBOL_TABLE_MAX_SIZE];  // hashtable bucketss
  int cnt;

  /*
   * Free's all associated memory with the symbol table
   *
   * Usage: CALL_NOARGS(st, call_destructor)
   */
  void (*call_destructor)(symbol_table_t* self);

  /*
   * Pre-loads the symbol table with al the keywords
   *
   * Usage: CALL_NOARGS(st, pre_load_keywords);
   */
  void (*pre_load_keywords)(symbol_table_t* self);

  /*
   * Performs a lookup of the symbol table, and inserts the lexeme with the
   * default type token and line number if not present
   *
   * Usage: CALL(st, lookup_or_insert, <lexeme_name>, <token_name>,
   * <line_number>)
   */
  symbol_table_entry_t* (*lookup_or_insert)(symbol_table_t* self,
                                            const char* lexeme,
                                            token_t default_type,
                                            int ln_num);

  /*
   * Displays the contents of the symbol table's entries
   *
   * Usage: CALL(st, display, stdout)
   */
  void (*display)(symbol_table_t* self, FILE* out);
};

/*
 * Creates a new symbol table instance. be sure to call preload_keywords!!!!!!!!
 */
extern symbol_table_t* new_symbol_table();

// -------------------------------------
