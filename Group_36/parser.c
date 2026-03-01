/*
 * Group - 36
 * Akshaj Prashanth Rao - 2022B5A70289P
 * Sania Siddiqui - 2022B5A70395P
 * Avni Tongia - 2022B4A71312P
 * Nandini Banka - 2022B4A70592P
 * Shaswat - 2022B3A70518P
 */

#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// PARSE-TABLE -------------------------

// Computes the FIRST set using an early-return approach
static terminal_set_t* compute_rule_first(grammar_t* g, grammar_rule_t* rule) {
  terminal_set_t* first_set = new_terminal_set();

  if (rule->body_length == 0) {
    CALL(first_set, add, EPS);
    return first_set;
  }

  size_t i = 0;
  while (i < rule->body_length) {
    grammar_symbol_t symbol = rule->body[i++];

    if (symbol.symbol_type == TERMINAL) {
      CALL(first_set, add, symbol.terminal);
      return first_set;  // Terminal found; derivation stops here.
    }

    terminal_set_t* non_term_first =
        CALL(g, get_first_set, symbol.non_terminal);
    bool has_eps = false;

    for (int t = 0; t < NUM_TERMINALS; t++) {
      if (non_term_first->contains[t]) {
        if (t == EPS) {
          has_eps = true;
        } else {
          CALL(first_set, add, t);
        }
      }
    }

    if (!has_eps) {
      return first_set;
    }
  }

  CALL(first_set, add, EPS);
  return first_set;
}

static void populate_sync_tokens(parse_table_t* self,
                                 token_t sychList[],
                                 int sychListSz) {
  grammar_t* g = self->grammar;
  int num_nt   = g->nt_dict->num_non_terminals;

  for (int i = 0; i < num_nt; i++) {
    for (int j = 0; j < sychListSz; j++) {
      if (self->table[i][sychList[j]] == PARSE_ERR) {
        self->table[i][sychList[j]] = PARSE_SYN;
      }
    }

    terminal_set_t* lhs_follow = CALL(g, get_follow_set, i);
    for (int j = 0; j < NUM_TERMINALS; j++) {
      if (self->table[i][j] == PARSE_ERR && lhs_follow->contains[j]) {
        self->table[i][j] = PARSE_SYN;
      }
    }
  }
}

static void pt_build(parse_table_t* self, token_t sychList[], int sychListSz) {
  grammar_t* grammar = self->grammar;
  int num_nt         = grammar->nt_dict->num_non_terminals;

  for (int i = 0; i < num_nt; i++) {
    for (int j = 0; j < NUM_TERMINALS; j++) {
      self->table[i][j] = PARSE_ERR;
    }
  }

  for (int i = 0; i < grammar->num_rules; i++) {
    grammar_rule_t* rule       = &grammar->productions[i];
    int lhs                    = rule->non_terminal_symbol;
    terminal_set_t* rule_first = compute_rule_first(grammar, rule);

    for (int t = 0; t < NUM_TERMINALS; t++) {
      if (t != EPS && rule_first->contains[t]) {
        self->table[lhs][t] = rule->rule_number;
      }
    }

    if (rule_first->contains[EPS]) {
      terminal_set_t* lhs_follow = CALL(grammar, get_follow_set, lhs);
      for (int t = 0; t < NUM_TERMINALS; t++) {
        if (t != EPS && lhs_follow->contains[t]) {
          self->table[lhs][t] = rule->rule_number;
        }
      }
    }
    CALL_NOARGS(rule_first, call_destructor);
  }

  populate_sync_tokens(self, sychList, sychListSz);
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
  parse_table_t* pt       = calloc(1, sizeof(parse_table_t));
  pt->grammar             = grammar;

  token_t default_syncs[] = {TK_EOF,      TK_SEM,      TK_CL,   TK_ENDRECORD,
                             TK_ENDUNION, TK_END,      TK_ELSE, TK_SQL,
                             TK_THEN,     TK_ENDWHILE, TK_ENDIF};
  pt->sych_list_size      = 11;
  memcpy(pt->sych_list, default_syncs, sizeof(default_syncs));

  int num_nt = grammar->nt_dict->num_non_terminals;
  pt->table  = malloc(num_nt * sizeof(int*));
  for (int i = 0; i < num_nt; i++) {
    pt->table[i] = calloc(NUM_TERMINALS, sizeof(int));
  }

  pt->build           = pt_build;
  pt->get_rule        = pt_get_rule;
  pt->call_destructor = pt_destroy;

  return pt;
}

// -------------------------------------

// PARSER ------------------------------

static void update_stack(parser_t* self,
                         parse_tree_node_t* parent,
                         int rule_id,
                         parse_stack_t* stack) {
  grammar_rule_t* rule = &self->grammar->productions[rule_id];

  if (rule->body_length == 1 && rule->body[0].symbol_type == TERMINAL &&
      rule->body[0].terminal == EPS) {
    parse_tree_node_t* eps_node = calloc(1, sizeof(parse_tree_node_t));
    eps_node->symbol            = rule->body[0];
    eps_node->record            = (lexer_record_t){EPS, strdup("eps"), -1};

    parent->children[0]         = eps_node;
    parent->num_children        = 1;
    return;
  }

  parent->num_children = rule->body_length;

  for (size_t i = 0; i < rule->body_length; i++) {
    parent->children[i]         = calloc(1, sizeof(parse_tree_node_t));
    parent->children[i]->symbol = rule->body[i];
  }

  for (int i = (int)rule->body_length - 1; i >= 0; i--) {
    CALL(stack, push, ((stack_element_t){rule->body[i], parent->children[i]}));
  }
}

// We use the method in the slides, where we blindly discard token till a
// sync token is reached
static void panic(parser_t* self, parse_stack_t* stack, lexer_record_t* ahead) {
  stack_element_t top_elem = CALL_NOARGS(stack, top);
  int nt_id                = top_elem.symbol.non_terminal;

  if (self->prev_error_line < ahead->line_num) {
    printf(
        "[PARSER ERROR, line Number %d]: Invalid token %s encountered with "
        "value %s, stack top %s\n",
        ahead->line_num, TOKEN_TO_STRING(ahead->token), ahead->lexeme,
        self->grammar->nt_dict->reverse_lookup[nt_id]);
    self->prev_error_line = ahead->line_num;
  }

  while (true) {
    int action = CALL(self->table, get_rule, nt_id, ahead->token);
    if (action != PARSE_ERR || ahead->token == TK_EOF) {
      if (action == PARSE_SYN) {
        CALL_NOARGS(stack, pop);
      }
      break;
    }
    *ahead = CALL_NOARGS(self->lexer, next_record);
  }
}

static parse_tree_node_t* parse(parser_t* self) {
  parse_tree_node_t* root = calloc(1, sizeof(parse_tree_node_t));
  parse_stack_t* stk      = new_stack();
  lexer_record_t ahead    = CALL_NOARGS(self->lexer, next_record);

  CALL(stk, push, ((stack_element_t){{TERMINAL, .terminal = TK_EOF}, NULL}));

  stack_element_t start_elem = {{NON_TERMINAL, .non_terminal = 0}, root};
  root->symbol               = start_elem.symbol;
  CALL(stk, push, start_elem);

  self->error = false;

  while (true) {
    stack_element_t top = CALL_NOARGS(stk, top);

    if (top.symbol.symbol_type == NON_TERMINAL) {
      int rule_id =
          CALL(self->table, get_rule, top.symbol.non_terminal, ahead.token);

      if (rule_id < 0) {
        self->error = true;
        panic(self, stk, &ahead);
      } else {
        CALL_NOARGS(stk, pop);
        update_stack(self, top.tree_node, rule_id, stk);
      }
    } else {
      if (top.symbol.terminal == TK_EOF && ahead.token == TK_EOF) {
        break;
      }

      if (top.symbol.terminal == ahead.token) {
        top.tree_node->record = ahead;
        CALL_NOARGS(stk, pop);
        ahead = CALL_NOARGS(self->lexer, next_record);
      } else {
        if (ahead.token != TK_EOF && self->prev_error_line < ahead.line_num) {
          printf(
              "[PARSER ERROR, line Number: %d] The token %s for lexeme %s does "
              "not match the expected token %s\n",
              ahead.line_num, TOKEN_TO_STRING(ahead.token), ahead.lexeme,
              TOKEN_TO_STRING(top.symbol.terminal));
          self->prev_error_line = ahead.line_num;
        }
        CALL_NOARGS(stk, pop);
        self->error = true;
      }
    }
  }

  printf(self->error ? "This program has syntactical mistakes\n"
                     : "No sytactical errors detected\n");

  free_stack(stk);
  return root;
}

static void print_details_to_file(parser_t* self,
                                  parse_tree_node_t* node,
                                  parse_tree_node_t* parent,
                                  FILE* fp,
                                  bool* is_first) {
  if (node == NULL)
    return;

  bool is_terminal = (node->symbol.symbol_type == TERMINAL);

  const char* lexeme =
      (is_terminal && node->record.lexeme) ? node->record.lexeme : "----";

  const char* current_node =
      is_terminal
          ? TOKEN_TO_STRING(node->symbol.terminal)
          : self->grammar->nt_dict->reverse_lookup[node->symbol.non_terminal];

  char line_str[20];
  if (is_terminal) {
    sprintf(line_str, "%d", node->record.line_num);
  } else {
    strcpy(line_str, "----");
  }

  const char* token_name =
      is_terminal ? TOKEN_TO_STRING(node->symbol.terminal) : "----";

  char value_str[30] = "----";
  if (is_terminal) {
    if (node->symbol.terminal == TK_NUM || node->symbol.terminal == TK_RNUM) {
      strcpy(value_str, node->record.lexeme);
    }
  }

  const char* parent_sym =
      parent
          ? self->grammar->nt_dict->reverse_lookup[parent->symbol.non_terminal]
          : "ROOT";

  const char* is_leaf = is_terminal ? "yes" : "no";

  const char* node_symbol =
      !is_terminal
          ? self->grammar->nt_dict->reverse_lookup[node->symbol.non_terminal]
          : "----";

  fprintf(fp, "%-20s %-20s %-10s %-20s %-20s %-20s %-15s %-25s\n", lexeme,
          current_node, line_str, token_name, value_str, parent_sym, is_leaf,
          node_symbol);
}

static void dfs(parser_t* self,
                parse_tree_node_t* node,
                parse_tree_node_t* parent,
                FILE* fp,
                bool* is_first) {
  if (node == NULL)
    return;

  if (node->num_children > 0) {
    dfs(self, node->children[0], node, fp, is_first);
  }

  print_details_to_file(self, node, parent, fp, is_first);

  for (int i = 1; i < node->num_children; i++) {
    dfs(self, node->children[i], node, fp, is_first);
  }
}

static void inorder_walk(parser_t* self, parse_tree_node_t* root, FILE* fp) {
  fprintf(fp, "%-20s %-20s %-10s %-20s %-20s %-20s %-15s %-25s\n", "lexeme",
          "CurrentNode", "lineno", "tokenName", "valueIfNumber",
          "parentNodeSymbol", "isLeafNode(yes/no)", "NodeSymbol");

  fprintf(fp,
          "--------------------------------------------------------------------"
          "--------------------------------------------------------------------"
          "---------------\n");

  bool is_first = true;
  dfs(self, root, NULL, fp, &is_first);
}

static void parser_destroy(parser_t* self) {
  free(self);
}

parser_t* new_parser(grammar_t* grammar, parse_table_t* pt, lexer_t* lx) {
  parser_t* p        = calloc(1, sizeof(parser_t));

  p->grammar         = grammar;
  p->table           = pt;
  p->lexer           = lx;
  p->prev_error_line = -1;
  p->error           = false;

  p->parse_grammar   = parse;
  p->inorder_walk    = inorder_walk;
  p->call_destructor = parser_destroy;

  return p;
}
