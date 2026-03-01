/*
* Group - 36
* Akshaj Prashanth Rao - 2022B5A70289P
* Sania Siddiqui - 2022B5A70395P
* Avni Tongia - 2022B4A71312P
* Nandini Banka - 2022B4A70592P
* Shaswat - 2022B3A70518P
*/

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "data_structures.h"
#include "lexerDef.h"

// DFA ---------------------------------

// Updates the DFA's internal state to the specified state number.
static void transition_to(dfa_t* dfa, uint32_t state) {
  dfa->state_num = state;
}

dfa_t* new_DFA() {
  dfa_t* dfa     = (dfa_t*)malloc(sizeof(dfa_t));
  dfa->state_num = 0;
  dfa->go_to     = transition_to;
  return dfa;
}

// -------------------------------------


// SYMBOL-TABLE ------------------------

// Searches for a lexeme in the symbol table, creating and returning a new entry if not found.
static symbol_table_entry_t* st_lookup_or_insert(symbol_table_t* st,
                                                 const char* lexeme,
                                                 token_t default_type,
                                                 int ln_num) {
  uint32_t idx               = hash(lexeme) % SYMBOL_TABLE_MAX_SIZE;
  symbol_table_entry_t* curr = st->buckets[idx];

  // See if the corresponding bucket already has this lexeme
  while (curr != NULL) {
    if (strcmp(curr->lexeme, lexeme) == 0) {
      return curr;
    }
    curr = curr->next;
  }

  // Doesn't have it, so make a new entry
  symbol_table_entry_t* new_entry =
      (symbol_table_entry_t*)malloc(sizeof(symbol_table_entry_t));

  new_entry->lexeme = strdup(lexeme);
  new_entry->token  = default_type;
  new_entry->lnn    = ln_num;

  // Add to bucket, and increase number of entries in table
  new_entry->next  = st->buckets[idx];
  st->buckets[idx] = new_entry;
  st->cnt += 1;

  return new_entry;
}


// Populates the symbol table with reserved keywords to ensure they are recognized as specific tokens rather than general identifiers.
static void pre_load_keywords(symbol_table_t* st) {
  st_lookup_or_insert(st, "with", TK_WITH, 0);
  st_lookup_or_insert(st, "parameters", TK_PARAMETERS, 0);
  st_lookup_or_insert(st, "end", TK_END, 0);
  st_lookup_or_insert(st, "while", TK_WHILE, 0);
  st_lookup_or_insert(st, "union", TK_UNION, 0);
  st_lookup_or_insert(st, "endunion", TK_ENDUNION, 0);
  st_lookup_or_insert(st, "definetype", TK_DEFINETYPE, 0);
  st_lookup_or_insert(st, "as", TK_AS, 0);
  st_lookup_or_insert(st, "type", TK_TYPE, 0);
  st_lookup_or_insert(st, "_main", TK_MAIN, 0);
  st_lookup_or_insert(st, "global", TK_GLOBAL, 0);
  st_lookup_or_insert(st, "parameter", TK_PARAMETER, 0);
  st_lookup_or_insert(st, "list", TK_LIST, 0);
  st_lookup_or_insert(st, "input", TK_INPUT, 0);
  st_lookup_or_insert(st, "output", TK_OUTPUT, 0);
  st_lookup_or_insert(st, "int", TK_INT, 0);
  st_lookup_or_insert(st, "real", TK_REAL, 0);
  st_lookup_or_insert(st, "endwhile", TK_ENDWHILE, 0);
  st_lookup_or_insert(st, "if", TK_IF, 0);
  st_lookup_or_insert(st, "then", TK_THEN, 0);
  st_lookup_or_insert(st, "endif", TK_ENDIF, 0);
  st_lookup_or_insert(st, "read", TK_READ, 0);
  st_lookup_or_insert(st, "write", TK_WRITE, 0);
  st_lookup_or_insert(st, "return", TK_RETURN, 0);
  st_lookup_or_insert(st, "call", TK_CALL, 0);
  st_lookup_or_insert(st, "record", TK_RECORD, 0);
  st_lookup_or_insert(st, "endrecord", TK_ENDRECORD, 0);
  st_lookup_or_insert(st, "else", TK_ELSE, 0);
}

static void call_destructor(symbol_table_t* st) {
  for (int i = 0; i < SYMBOL_TABLE_MAX_SIZE; i++) {
    symbol_table_entry_t* curr = st->buckets[i];
    while (curr) {
      symbol_table_entry_t* temp = curr;
      curr                       = curr->next;
      free(temp->lexeme);
      free(temp);
    }
  }
  free(st);
}

static void st_display(symbol_table_t* st, FILE* out) {
  for (int i = 0; i < SYMBOL_TABLE_MAX_SIZE; i++) {
    symbol_table_entry_t* curr = st->buckets[i];
    while (curr) {
      fprintf(
          out,
          "Lexeme: %-15s | Token: %-12s | Line number where first seen: %d\n",
          curr->lexeme, TOKEN_TO_STRING(curr->token), curr->lnn);
      curr = curr->next;
    }
  }
}

symbol_table_t* new_symbol_table() {
  symbol_table_t* st    = calloc(1, sizeof(symbol_table_t));

  st->lookup_or_insert  = st_lookup_or_insert;
  st->pre_load_keywords = pre_load_keywords;
  st->call_destructor   = call_destructor;
  st->display           = st_display;

  return st;
}

// -------------------------------------
