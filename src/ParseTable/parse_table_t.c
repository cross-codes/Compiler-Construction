#include "parse_table_t.h"
#include <stdio.h>
#include <stdlib.h>

static terminal_set_t* compute_rule_first(grammar_t* g, grammar_rule_t* rule) {
  terminal_set_t* rule_first = new_terminal_set();
  bool can_eps               = true;

  for (size_t i = 0; i < rule->body_length && can_eps; i++) {
    grammar_symbol_t sym = rule->body[i];

    if (sym.symbol_type == TERMINAL) {
      CALL(rule_first, add, sym.terminal);
      can_eps = false;
    } else {
      terminal_set_t* nt_first = CALL(g, get_first, sym.non_terminal);
      for (int t = 0; t < NUM_TERMINALS; t++) {
        if (t != EPS && nt_first->contains[t]) {
          CALL(rule_first, add, t);
        }
      }
      if (!nt_first->contains[EPS]) {
        can_eps = false;
      }
    }
  }

  if (can_eps || rule->body_length == 0) {
    CALL(rule_first, add, EPS);
  }

  return rule_first;
}

static void pt_build(parse_table_t* self, token_t sychList[], int sychListSz) {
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

  for (int i = 0; i < num_nt; i++) {
    for (int j = 0; j < sychListSz; j++) {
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

  // These are not causing the same errors as in the provided example, maybe
  // too aggressive
  pt->sych_list[0] = TK_EOF;
  pt->sych_list[1] = TK_SEM;
  pt->sych_list[2] = TK_CL;
  pt->sych_list[3] = TK_ENDRECORD;
  pt->sych_list[4] = TK_ENDUNION;
  pt->sych_list[5] = TK_END;
  pt->sych_list[6] = TK_ELSE;
  pt->sych_list[7] = TK_SQL;
  pt->sych_list[8] = TK_THEN;
  pt->sych_list[9] = TK_ENDWHILE;
  pt->sych_list[10] = TK_ENDIF;
  pt->sych_list_size = 11;

  int num_nt        = grammar->nt_dict->num_non_terminals;
  pt->table         = calloc(num_nt, sizeof(int*));
  for (int i = 0; i < num_nt; i++) {
    pt->table[i] = calloc(NUM_TERMINALS, sizeof(int));
  }

  pt->build           = pt_build;
  pt->get_rule        = pt_get_rule;
  pt->call_destructor = pt_destroy;

  return pt;
}
