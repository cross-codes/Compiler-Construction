#pragma once

#include <stdio.h>
#include "../defines.h"
#include "symbol_table_entry.h"

typedef struct symbol_table_t symbol_table_t;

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
