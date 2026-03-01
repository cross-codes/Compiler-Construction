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

// Computes the FIRST set for a specific production rule by scanning its body from left to right.
// FOLLOW set is in grammar definition (parseDef)
static terminal_set_t* compute_rule_first(grammar_t* g, grammar_rule_t* rule) {
  terminal_set_t* first_set = new_terminal_set();
  bool eps                  = true;

  for (size_t i = 0; i < rule->body_length && eps; i++) {
    grammar_symbol_t symbol = rule->body[i];

    if (symbol.symbol_type == TERMINAL) {
      CALL(first_set, add, symbol.terminal);
      eps = false;
    } else {
      terminal_set_t* non_term_first =
          CALL(g, get_first_set, symbol.non_terminal);
      for (int t = 0; t < NUM_TERMINALS; t++) {
        if (t != EPS && non_term_first->contains[t]) {
          CALL(first_set, add, t);
        }
      }
      if (!non_term_first->contains[EPS]) {
        eps = false;
      }
    }
  }

  if (eps || rule->body_length == 0) {
    CALL(first_set, add, EPS);
  }

  return first_set;
}

// Constructs the predictive parsing table and integrates synchronizing tokens for error recovery.
static void pt_build(parse_table_t* self, token_t sychList[], int sychListSz) {
  grammar_t* grammar    = self->grammar;
  int num_non_terminals = grammar->nt_dict->num_non_terminals;

  for (int i = 0; i < num_non_terminals; i++) {
    for (int j = 0; j < NUM_TERMINALS; j++) {
      self->table[i][j] = PARSE_ERR;
    }
  }

  for (int i = 0; i < grammar->num_rules; i++) {
    grammar_rule_t* rule       = &grammar->productions[i];
    int lhs                    = rule->non_terminal_symbol;

    terminal_set_t* rule_first = compute_rule_first(grammar, rule);

    for (int t = 0; t < NUM_TERMINALS; t++) {
      if (rule_first->contains[t] && t != EPS) {
        self->table[lhs][t] = rule->rule_number;
      }
    }

    if (rule_first->contains[EPS]) {
      terminal_set_t* lhs_follow = CALL(grammar, get_follow_set, lhs);
      for (int t = 0; t < NUM_TERMINALS; t++) {
        if (lhs_follow->contains[t] && t != EPS) {
          self->table[lhs][t] = rule->rule_number;
        }
      }
    }

    CALL_NOARGS(rule_first, call_destructor);
  }

  for (int i = 0; i < num_non_terminals; i++) {
    for (int j = 0; j < sychListSz; j++) {
      if (self->table[i][sychList[j]] == PARSE_ERR) {
        self->table[i][sychList[j]] = PARSE_SYN;
      }
    }
    terminal_set_t* lhs_follow = CALL(grammar, get_follow_set, i);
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
  pt->sych_list[0]      = TK_EOF;
  pt->sych_list[1]      = TK_SEM;
  pt->sych_list[2]      = TK_CL;
  pt->sych_list[3]      = TK_ENDRECORD;
  pt->sych_list[4]      = TK_ENDUNION;
  pt->sych_list[5]      = TK_END;
  pt->sych_list[6]      = TK_ELSE;
  pt->sych_list[7]      = TK_SQL;
  pt->sych_list[8]      = TK_THEN;
  pt->sych_list[9]      = TK_ENDWHILE;
  pt->sych_list[10]     = TK_ENDIF;
  pt->sych_list_size    = 11;

  int num_non_terminals = grammar->nt_dict->num_non_terminals;
  pt->table             = calloc(num_non_terminals, sizeof(int*));
  for (int i = 0; i < num_non_terminals; i++) {
    pt->table[i] = calloc(NUM_TERMINALS, sizeof(int));
  }

  pt->build           = pt_build;
  pt->get_rule        = pt_get_rule;
  pt->call_destructor = pt_destroy;

  return pt;
}

// -------------------------------------

// PARSER ------------------------------

//Processes a production rule by creating child nodes in the parse tree and updating the parsing stack.
static void expand_rule(parser_t* self,
                        parse_tree_node_t* parent_node,
                        int rule_id,
                        parse_stack_t* stack) {
  grammar_rule_t* rule = &self->grammar->productions[rule_id];

  if (rule->body_length == 1 && rule->body[0].symbol_type == TERMINAL &&
      rule->body[0].terminal == EPS) {
    parse_tree_node_t* eps_node = calloc(1, sizeof(parse_tree_node_t));
    eps_node->symbol            = rule->body[0];

    lexer_record_t eps_record   = {EPS, strdup("eps"), -1};
    eps_node->record            = eps_record;

    parent_node->children[0]    = eps_node;
    parent_node->num_children   = 1;

    return;
  }

  parent_node->num_children = rule->body_length;

  for (size_t i = 0; i < rule->body_length; i++) {
    parse_tree_node_t* child = calloc(1, sizeof(parse_tree_node_t));
    child->symbol            = rule->body[i];

    parent_node->children[i] = child;
  }

  for (int i = rule->body_length - 1; i >= 0; i--) {
    stack_element_t elem = {rule->body[i], parent_node->children[i]};
    CALL(stack, push, elem);
  }
}

// Handles syntax errors by skipping tokens or popping the stack until a synchronizing state is reached.
static void panic(parser_t* self, parse_stack_t* stack, lexer_record_t* ahead) {
  stack_element_t top_elem = CALL_NOARGS(stack, top);
  int non_terminal_id      = top_elem.symbol.non_terminal;

  int prod_idx = CALL(self->table, get_rule, non_terminal_id, ahead->token);

  if (prod_idx == PARSE_ERR) {
    if (self->prev_error_line < ahead->line_num) {
      fprintf(stdout,
              "[PARSER ERROR, line Number %d]: Invalid token %s encountered "
              "with value "
              "%s stack top %s\n",
              ahead->line_num, TOKEN_TO_STRING(ahead->token), ahead->lexeme,
              self->grammar->nt_dict->reverse_lookup[non_terminal_id]);
      self->prev_error_line = ahead->line_num;
    }

    *ahead   = CALL_NOARGS(self->lexer, next_record);
    prod_idx = CALL(self->table, get_rule, non_terminal_id, ahead->token);
  }

  if (prod_idx == PARSE_SYN) {
    if (ahead->token != TK_EOF && self->prev_error_line < ahead->line_num) {
      fprintf(stdout,
              "[PARSER ERROR, line Number %d]: Invalid token %s encountered "
              "with value "
              "%s stack top %s\n",
              ahead->line_num, TOKEN_TO_STRING(ahead->token), ahead->lexeme,
              self->grammar->nt_dict->reverse_lookup[non_terminal_id]);
      self->prev_error_line = ahead->line_num;
    }

    CALL_NOARGS(stack, pop);
  }
}

// Main parsing loop that orchestrates the lexer, stack, and table to construct the parse tree.
static parse_tree_node_t* parse(parser_t* self) {
  parse_tree_node_t* root = calloc(1, sizeof(parse_tree_node_t));
  parse_stack_t* stk      = new_stack();

  lexer_record_t ahead    = CALL_NOARGS(self->lexer, next_record);

  stack_element_t dollar;
  dollar.symbol.symbol_type = TERMINAL;
  dollar.symbol.terminal    = TK_EOF;
  dollar.tree_node          = NULL;
  CALL(stk, push, dollar);

  stack_element_t start_elem;
  start_elem.symbol.symbol_type  = NON_TERMINAL;
  start_elem.symbol.non_terminal = 0;
  start_elem.tree_node           = root;

  root->symbol                   = start_elem.symbol;
  CALL(stk, push, start_elem);

  bool accepted = false;
  self->error   = false;

  while (!accepted) {
    stack_element_t t = CALL_NOARGS(stk, top);
    /* printf("Stack peek: %d\n", t.symbol.terminal); */

    if (t.symbol.symbol_type == NON_TERMINAL) {
      int prod_num =
          CALL(self->table, get_rule, t.symbol.non_terminal, ahead.token);

      if (prod_num < 0) {  // PARSE_ERR or PARSE_SYN
        self->error = true;
        panic(self, stk, &ahead);
      } else {
        CALL_NOARGS(stk, pop);
        expand_rule(self, t.tree_node, prod_num, stk);
      }

    } else {  // TERMINAL
      if (t.symbol.terminal == TK_EOF && ahead.token == TK_EOF) {
        accepted = true;
        break;
      }

      if (t.symbol.terminal == ahead.token) {
        t.tree_node->record = ahead;
        CALL_NOARGS(stk, pop);
        ahead = CALL_NOARGS(self->lexer, next_record);
      } else {
        if (ahead.token != TK_EOF && self->prev_error_line < ahead.line_num) {
          fprintf(stdout,
                  "[PARSER ERROR, line Number: %d] The token %s for lexeme %s "
                  "does not "
                  "match the expected token %s\n",
                  ahead.line_num, TOKEN_TO_STRING(ahead.token), ahead.lexeme,
                  TOKEN_TO_STRING(t.symbol.terminal));
          self->prev_error_line = ahead.line_num;
        }
        CALL_NOARGS(stk, pop);
        self->error = true;
      }
    }
  }

  if (self->error) {
    printf("Program is not syntactically correct\n");
  } else {
    printf("Program is syntactically correct\n");
  }

  free_stack(stk);
  return root;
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

  char lexeme[50]       = "N/A";
  char current_node[50] = "";
  int line              = -1;
  char token_name[50]   = "N/A";
  char value[50]        = "N/A";
  char parent_node_sym[50];
  char is_leaf[10]     = "no";
  char node_symbol[50] = "N/A";

  if (parent == NULL) {
    sprintf(parent_node_sym, "ROOT");
  } else {
    sprintf(
        parent_node_sym, "%s",
        self->grammar->nt_dict->reverse_lookup[parent->symbol.non_terminal]);
  }

  if (node->symbol.symbol_type == TERMINAL) {
    if (node->record.lexeme)
      sprintf(lexeme, "%s", node->record.lexeme);
    sprintf(current_node, "%s", TOKEN_TO_STRING(node->symbol.terminal));
    line = node->record.line_num;
    sprintf(token_name, "%s", TOKEN_TO_STRING(node->symbol.terminal));

    if (node->symbol.terminal == TK_NUM || node->symbol.terminal == TK_RNUM) {
      sprintf(value, "%s", node->record.lexeme);
    }
    sprintf(is_leaf, "yes");

  } else {
    sprintf(current_node, "%s",
            self->grammar->nt_dict->reverse_lookup[node->symbol.non_terminal]);
    sprintf(node_symbol, "%s",
            self->grammar->nt_dict->reverse_lookup[node->symbol.non_terminal]);
  }

  if (!(*is_first)) {
    fprintf(fp, "          |\n");
    fprintf(fp, "          V\n");
  }
  *is_first = false;

  fprintf(fp, "{ %s, %s, %s, %s, %d, %s, %s }\n", current_node, lexeme,
          token_name, node_symbol, line, parent_node_sym, is_leaf);

  for (int i = 1; i < node->num_children; i++) {
    dfs(self, node->children[i], node, fp, is_first);
  }
}

static void inorder_walk(parser_t* self, parse_tree_node_t* root, FILE* fp) {
  fprintf(fp,
          "{ current_node, lexeme, token_name, node_symbol, line, "
          "parent_node_symbol, is_leaf? }\n");
  fprintf(fp, "          |\n");
  fprintf(fp, "          V\n");

  bool is_first = true;
  dfs(self, root, NULL, fp, &is_first);
}

static void parser_destroy(parser_t* self) {
  free(self);
}

parser_t* new_parser(grammar_t* grammar, parse_table_t* pt, lexer_t* lex) {
  parser_t* p        = calloc(1, sizeof(parser_t));

  p->grammar         = grammar;
  p->table           = pt;
  p->lexer           = lex;
  p->prev_error_line = -1;
  p->error           = false;

  p->parse_grammar   = parse;
  p->inorder_walk    = inorder_walk;
  p->call_destructor = parser_destroy;

  return p;
}

// -------------------------------------
