/*
 * Group - 36
 * Akshaj Prashanth Rao - 2022B5A70289P
 * Sania Siddiqui - 2022B5A70395P
 * Avni Tongia - 2022B4A71312P
 * Nandini Banka - 2022B4A70592P
 * Shaswat - 2022B3A70518P
 */

#include "parserDef.h"
#include "data_structures.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// NON-TERMINAL DICTIONARY -------------

// Maps a non-terminal string to a unique integer ID, inserting it into the
// dictionary if it doesn't exist.
static int get_or_insert(grammar_dict_t* self, const char* lexeme) {
  uint32_t idx               = hash(lexeme) % GRAMMAR_HASH_SIZE;
  grammar_dict_entry_t* curr = self->buckets[idx];

  while (curr != NULL) {
    if (strcmp(curr->lexeme, lexeme) == 0) {
      return curr->id;
    }
    curr = curr->next;
  }

  grammar_dict_entry_t* new_entry =
      (grammar_dict_entry_t*)malloc(sizeof(grammar_dict_entry_t));
  new_entry->lexeme                   = strdup(lexeme);
  new_entry->id                       = self->num_non_terminals;

  new_entry->next                     = self->buckets[idx];
  self->buckets[idx]                  = new_entry;
  self->reverse_lookup[new_entry->id] = new_entry->lexeme;
  self->num_non_terminals++;
  return new_entry->id;
}

// Retrieves the unique ID of a non-terminal by its string name, returning -1 if
// not found.
static int lookup(grammar_dict_t* self, const char* lexeme) {
  uint32_t idx               = hash(lexeme) % GRAMMAR_HASH_SIZE;
  grammar_dict_entry_t* curr = self->buckets[idx];

  while (curr != NULL) {
    if (strcmp(curr->lexeme, lexeme) == 0) {
      return curr->id;
    }
    curr = curr->next;
  }
  return -1;
}

static void fill(grammar_dict_t* self, const char* filepath) {
  FILE* fp = fopen(filepath, "r");
  char word[128];
  while (fscanf(fp, "%127s", word) == 1) {
    if (word[0] == '<') {
      self->get_or_insert(self, word);
    }
  }

  fclose(fp);
}

static void destroy(grammar_dict_t* self) {
  for (int i = 0; i < GRAMMAR_HASH_SIZE; i++) {
    grammar_dict_entry_t* curr = self->buckets[i];
    while (curr) {
      grammar_dict_entry_t* temp = curr;
      curr                       = curr->next;
      free(temp->lexeme);
      free(temp);
    }
  }
  free(self);
}

grammar_dict_t* new_grammar_dict() {
  grammar_dict_t* dict     = (grammar_dict_t*)calloc(1, sizeof(grammar_dict_t));

  dict->get_or_insert      = get_or_insert;
  dict->lookup             = lookup;
  dict->populate_from_file = fill;
  dict->destroy            = destroy;

  return dict;
}

// -------------------------------------

// GRAMMAR -----------------------------

// Iteratively computes the FIRST sets for all non-terminals in the grammar
// until no more changes occur. The other one was per rule
static void compute_first_sets(grammar_t* self) {
  bool changed;

  // Standard algorithm translated from the slides
  do {
    changed = false;
    for (int i = self->num_rules - 1; i >= 0; i--) {
      grammar_rule_t production = self->productions[i];

      int A                     = production.non_terminal_symbol;
      bool can_eps              = true;

      for (size_t j = 0; j < production.body_length && can_eps; j++) {
        grammar_symbol_t symbol = production.body[j];

        if (symbol.symbol_type == TERMINAL) {
          if (!self->first_sets[A]->contains[symbol.terminal]) {
            // Add terminal to FIRST(A)
            CALL(self->first_sets[A], add, symbol.terminal);
            changed = true;
          }
          can_eps = false;
        } else {
          int B = symbol.non_terminal;
          for (int t = 0; t < NUM_TERMINALS; t++) {
            if (t != EPS && self->first_sets[B]->contains[t]) {
              if (!self->first_sets[A]->contains[t]) {
                CALL(self->first_sets[A], add, t);
                changed = true;
              }
            }
          }
          if (!self->first_sets[B]->contains[EPS]) {
            can_eps = false;
          }
        }
      }

      if (can_eps) {
        if (!self->first_sets[A]->contains[EPS]) {
          CALL(self->first_sets[A], add, EPS);
          changed = true;
        }
      }
    }
  } while (changed);
}

// Iteratively computes the FOLLOW sets for all non-terminals until they
// stabilize.
static void compute_follow_sets(grammar_t* self) {
  CALL(self->follow_sets[0], add, TK_EOF);
  bool changed;

  // Standard algorithm from the slides
  do {
    changed = false;
    for (int i = 0; i < self->num_rules; i++) {
      grammar_rule_t production = self->productions[i];
      int A                     = production.non_terminal_symbol;

      for (size_t j = 0; j < production.body_length; j++) {
        grammar_symbol_t sym = self->productions[i].body[j];

        if (sym.symbol_type == NON_TERMINAL) {
          int B                             = sym.non_terminal;
          bool beta_eps                     = true;
          bool temp_contains[NUM_TERMINALS] = {
              0};  // Temporary 'set' instead of reallocation

          for (size_t k = j + 1; k < production.body_length && beta_eps; k++) {
            grammar_symbol_t next_sym = self->productions[i].body[k];

            if (next_sym.symbol_type == TERMINAL) {
              temp_contains[next_sym.terminal] = true;
              beta_eps                         = false;
            } else {
              int C = next_sym.non_terminal;
              for (int t = 0; t < NUM_TERMINALS; t++) {
                if (t != EPS && self->first_sets[C]->contains[t]) {
                  temp_contains[t] = true;
                }
              }
              if (!self->first_sets[C]->contains[EPS]) {
                beta_eps = false;
              }
            }
          }

          for (int t = 0; t < NUM_TERMINALS; t++) {
            if (temp_contains[t] && t != EPS) {
              if (!self->follow_sets[B]->contains[t]) {
                CALL(self->follow_sets[B], add, t);
                changed = true;
              }
            }
          }

          if (beta_eps) {
            for (int t = 0; t < NUM_TERMINALS; t++) {
              if (self->follow_sets[A]->contains[t]) {
                if (!self->follow_sets[B]->contains[t]) {
                  CALL(self->follow_sets[B], add, t);
                  changed = true;
                }
              }
            }
          }
        }
      }
    }
  } while (changed);
}

// Parses a grammar file to initialize production rules and compute all FIRST
// and FOLLOW sets.
static void load(grammar_t* self, const char* filepath) {
  CALL(self->nt_dict, populate_from_file, filepath);

  int num_nt        = self->nt_dict->num_non_terminals;
  self->first_sets  = calloc(num_nt, sizeof(terminal_set_t*));
  self->follow_sets = calloc(num_nt, sizeof(terminal_set_t*));

  for (int i = 0; i < num_nt; i++) {
    self->first_sets[i]  = new_terminal_set();
    self->follow_sets[i] = new_terminal_set();
  }

  FILE* fp = fopen(filepath, "r");

  char line[256];
  char* token;
  self->num_rules = 0;

  while (fgets(line, sizeof(line), fp) != NULL) {
    if (strspn(line, " \t\r\n") == strlen(line))
      continue;

    token                                          = strtok(line, " \t\r\n");
    self->productions[self->num_rules].rule_number = self->num_rules;
    self->productions[self->num_rules].non_terminal_symbol =
        CALL(self->nt_dict, lookup, token);

    token           = strtok(NULL, " \t\r\n");  // ===> skipped

    token           = strtok(NULL, " \t\r\n");
    size_t body_idx = 0;

    while (token != NULL) {
      if (token[0] == '<') {
        self->productions[self->num_rules].body[body_idx].symbol_type =
            NON_TERMINAL;
        self->productions[self->num_rules].body[body_idx].non_terminal =
            CALL(self->nt_dict, lookup, token);
      } else {
        self->productions[self->num_rules].body[body_idx].symbol_type =
            TERMINAL;
        self->productions[self->num_rules].body[body_idx].terminal =
            str_to_token(token);
      }
      body_idx++;
      token = strtok(NULL, " \t\r\n");
    }
    self->productions[self->num_rules].body_length = body_idx;
    self->num_rules++;
  }
  fclose(fp);

  compute_first_sets(self);
  compute_follow_sets(self);
}

static terminal_set_t* get_first_set(grammar_t* self, int nt_id) {
  return self->first_sets[nt_id];
}

static terminal_set_t* get_follow_set(grammar_t* self, int nt_id) {
  return self->follow_sets[nt_id];
}

static void print_sets(grammar_t* self) {
  for (int i = 0; i < self->nt_dict->num_non_terminals; i++) {
    printf("Nonterminal: %s\n", self->nt_dict->reverse_lookup[i]);

    printf("  FIRST: { ");
    for (int t = 0; t < NUM_TERMINALS; t++) {
      if (self->first_sets[i]->contains[t])
        printf("%s ", TOKEN_TO_STRING(t));
    }
    printf("}\n  FOLLOW: { ");
    for (int t = 0; t < NUM_TERMINALS; t++) {
      if (self->follow_sets[i]->contains[t])
        printf("%s ", TOKEN_TO_STRING(t));
    }
    printf("}\n");
  }
}

static void grammar_destroy(grammar_t* self) {
  if (self->first_sets && self->follow_sets) {
    for (int i = 0; i < self->nt_dict->num_non_terminals; i++) {
      CALL_NOARGS(self->first_sets[i], call_destructor);
      CALL_NOARGS(self->follow_sets[i], call_destructor);
    }
    free(self->first_sets);
    free(self->follow_sets);
  }
  CALL_NOARGS(self->nt_dict, destroy);
  free(self);
}

grammar_t* new_grammar() {
  grammar_t* g       = calloc(1, sizeof(grammar_t));
  g->nt_dict         = new_grammar_dict();

  g->load            = load;
  g->get_first_set   = get_first_set;
  g->get_follow_set  = get_follow_set;
  g->print_sets      = print_sets;
  g->call_destructor = grammar_destroy;

  return g;
}

// -------------------------------------
