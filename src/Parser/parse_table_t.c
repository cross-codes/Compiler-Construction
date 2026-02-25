#include "parse_table_t.h"
#include <stdio.h>
#include <stdlib.h>

static terminal_set_t* compute_rule_first(grammar_t* g, grammar_rule_t* rule) {
  terminal_set_t* rule_first = new_terminal_set();
  bool canEpsilon            = true;

  for (size_t i = 0; i < rule->body_length && canEpsilon; i++) {
    grammar_symbol_t sym = rule->body[i];

    if (sym.symbol_type == TERMINAL) {
      CALL(rule_first, add, sym.terminal);
      canEpsilon = false;
    } else {
      terminal_set_t* nt_first = CALL(g, get_first, sym.non_terminal);
      for (int t = 0; t < NUM_TERMINALS; t++) {
        if (t != EPS && nt_first->contains[t]) {
          CALL(rule_first, add, t);
        }
      }
      if (!nt_first->contains[EPS]) {
        canEpsilon = false;
      }
    }
  }

  if (canEpsilon || rule->body_length == 0) {
    CALL(rule_first, add, EPS);
  }

  return rule_first;
}

static void pt_build(parse_table_t* self) {
  grammar_t* g = self->grammar;
  int num_nt   = g->nt_dict->num_non_terminals;

  for (int i = 0; i < num_nt; i++) {
    for (int j = 0; j < NUM_TERMINALS; j++) {
      self->table[i][j] = PARSE_ERR;
    }
  }

  for (int i = 0; i < g->num_rules; i++) {
    grammar_rule_t* rule       = &g->productions[i];
    int lhs                    = rule->non_terminal_symbol;

    terminal_set_t* rule_first = compute_rule_first(g, rule);

    for (int t = 0; t < NUM_TERMINALS; t++) {
      if (rule_first->contains[t] && t != EPS) {
        self->table[lhs][t] = rule->rule_number;
      }
    }

    if (rule_first->contains[EPS]) {
      terminal_set_t* lhs_follow = CALL(g, get_follow, lhs);
      for (int t = 0; t < NUM_TERMINALS; t++) {
        if (lhs_follow->contains[t] && t != EPS) {
          self->table[lhs][t] = rule->rule_number;
        }
      }
    }

    CALL_NOARGS(rule_first, call_destructor);
  }

  token_t sychList[] = {TK_EOF,   TK_SEM, TK_ENDRECORD, TK_ENDUNION,
                        TK_ENDIF, TK_END, TK_ENDWHILE,  TK_ELSE,
                        TK_CL,    TK_SQL, TK_THEN};
  int synchListSz    = 11;

  for (int i = 0; i < num_nt; i++) {
    for (int j = 0; j < synchListSz; j++) {
      if (self->table[i][sychList[j]] == PARSE_ERR) {
        self->table[i][sychList[j]] = PARSE_SYN;
      }
    }
    terminal_set_t* lhs_follow = CALL(g, get_follow, i);
    for (int j = 0; j < NUM_TERMINALS; j++) {
      if (self->table[i][j] == PARSE_ERR && lhs_follow->contains[j]) {
        self->table[i][j] = PARSE_SYN;
      }
    }
  }
}

static int pt_get_rule(parse_table_t* self, int nt_id, token_t token) {
  return self->table[nt_id][token];
}

static void pt_print_csv(parse_table_t* self, const char* filename) {
  FILE* fp     = fopen(filename, "w");
  grammar_t* g = self->grammar;
  int num_nt   = g->nt_dict->num_non_terminals;

  fprintf(fp, "%-20s,", "Non-terminal");
  for (int i = 0; i < NUM_TERMINALS; i++) {
    fprintf(fp, "%-12s,", TOKEN_TO_STRING(i));
  }
  fprintf(fp, "\n");

  for (int i = 0; i < num_nt; i++) {
    fprintf(fp, "%-20s,", g->nt_dict->reverse_lookup[i]);
    for (int j = 0; j < NUM_TERMINALS; j++) {
      int prod = self->table[i][j];
      if (prod >= 0) {
        fprintf(fp, "%-12d,", prod);
      } else if (prod == PARSE_ERR) {
        fprintf(fp, "%-12s,", "Error");
      } else {
        fprintf(fp, "%-12s,", "Syn");
      }
    }
    fprintf(fp, "\n");
  }
  fclose(fp);
}

static void pt_destroy(parse_table_t* self) {
  int num_nt = self->grammar->nt_dict->num_non_terminals;
  for (int i = 0; i < num_nt; i++) {
    free(self->table[i]);
  }
  free(self->table);
  free(self);
}

parse_table_t* new_parse_table(grammar_t* grammar) {
  parse_table_t* pt = calloc(1, sizeof(parse_table_t));
  pt->grammar       = grammar;

  int num_nt        = grammar->nt_dict->num_non_terminals;
  pt->table         = calloc(num_nt, sizeof(int*));
  for (int i = 0; i < num_nt; i++) {
    pt->table[i] = calloc(NUM_TERMINALS, sizeof(int));
  }

  pt->build           = pt_build;
  pt->get_rule        = pt_get_rule;
  pt->print_csv       = pt_print_csv;
  pt->call_destructor = pt_destroy;

  return pt;
}
