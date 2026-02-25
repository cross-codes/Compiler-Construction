#include "parser_t.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void expand_rule(parser_t* self,
                        parse_tree_node_t* parent_node,
                        int rule_id,
                        parse_stack_t* stack) {
  grammar_rule_t* rule = &self->grammar->productions[rule_id];

  if (rule->body_length == 1 && rule->body[0].symbol_type == TERMINAL &&
      rule->body[0].terminal == EPS) {
    parse_tree_node_t* eps_node = calloc(1, sizeof(parse_tree_node_t));
    eps_node->symbol            = rule->body[0];

    lexer_record_t eps_record;
    eps_record.token          = EPS;
    eps_record.lexeme         = strdup("eps");
    eps_record.line_num       = -1;
    eps_node->record          = eps_record;

    parent_node->children[0]  = eps_node;
    parent_node->num_children = 1;

    return;
  }

  parent_node->num_children = rule->body_length;

  if (rule->body_length > MAXIMUM_SYMBOLS_PER_RULE) {
    fprintf(stderr, "FATAL: Rule length exceeds MAX_CHILDREN (%d)\n",
            MAXIMUM_SYMBOLS_PER_RULE);
    exit(EXIT_FAILURE);
  }

  for (size_t i = 0; i < rule->body_length; i++) {
    parse_tree_node_t* child = calloc(1, sizeof(parse_tree_node_t));
    child->symbol            = rule->body[i];

    parent_node->children[i] = child;
  }

  for (int i = rule->body_length - 1; i >= 0; i--) {
    stack_element_t elem;
    elem.symbol    = rule->body[i];
    elem.tree_node = parent_node->children[i];
    CALL(stack, push, elem);
  }
}

static void panic(parser_t* self,
                  parse_stack_t* stack,
                  lexer_record_t* lookahead) {
  stack_element_t top_elem = CALL_NOARGS(stack, top);
  int nt_id                = top_elem.symbol.non_terminal;

  int prod_num = CALL(self->table, get_rule, nt_id, lookahead->token);

  if (prod_num == PARSE_ERR) {
    if (self->last_line_reported < lookahead->line_num) {
      fprintf(stdout,
              "[PARSER ERROR, line Number %d]: Invalid token %s encountered "
              "with value "
              "%s stack top %s\n",
              lookahead->line_num, TOKEN_TO_STRING(lookahead->token),
              lookahead->lexeme, self->grammar->nt_dict->reverse_lookup[nt_id]);
      self->last_line_reported = lookahead->line_num;
    }

    *lookahead = CALL_NOARGS(self->lexer, next_record);
    prod_num   = CALL(self->table, get_rule, nt_id, lookahead->token);
  }

  if (prod_num == PARSE_SYN) {
    if (lookahead->token != TK_EOF &&
        self->last_line_reported < lookahead->line_num) {
      fprintf(stdout,
              "[PARSER ERROR, line Number %d]: Invalid token %s encountered "
              "with value "
              "%s stack top %s\n",
              lookahead->line_num, TOKEN_TO_STRING(lookahead->token),
              lookahead->lexeme, self->grammar->nt_dict->reverse_lookup[nt_id]);
      self->last_line_reported = lookahead->line_num;
    }

    CALL_NOARGS(stack, pop);
  }
}

static parse_tree_node_t* parser_parse(parser_t* self) {
  parse_tree_node_t* root  = calloc(1, sizeof(parse_tree_node_t));
  parse_stack_t* s         = new_stack();

  lexer_record_t lookahead = CALL_NOARGS(self->lexer, next_record);

  stack_element_t eof_elem;
  eof_elem.symbol.symbol_type = TERMINAL;
  eof_elem.symbol.terminal    = TK_EOF;
  eof_elem.tree_node          = NULL;
  CALL(s, push, eof_elem);

  stack_element_t start_elem;
  start_elem.symbol.symbol_type  = NON_TERMINAL;
  start_elem.symbol.non_terminal = 0;
  start_elem.tree_node           = root;

  root->symbol                   = start_elem.symbol;
  CALL(s, push, start_elem);

  bool accepted        = false;
  self->error_detected = false;

  while (!accepted) {
    stack_element_t t = CALL_NOARGS(s, top);
    /* printf("Stack peek: %d\n", t.symbol.terminal); */

    if (t.symbol.symbol_type == NON_TERMINAL) {
      int prod_num =
          CALL(self->table, get_rule, t.symbol.non_terminal, lookahead.token);

      if (prod_num < 0) {  // PARSE_ERR or PARSE_SYN
        self->error_detected = true;
        panic(self, s, &lookahead);
      } else {
        CALL_NOARGS(s, pop);
        expand_rule(self, t.tree_node, prod_num, s);
      }

    } else {  // TERMINAL
      if (t.symbol.terminal == TK_EOF && lookahead.token == TK_EOF) {
        accepted = true;
        break;
      }

      if (t.symbol.terminal == lookahead.token) {
        t.tree_node->record = lookahead;  // Attach lexer record to leaf node
        CALL_NOARGS(s, pop);
        lookahead = CALL_NOARGS(self->lexer, next_record);
      } else {
        if (lookahead.token != TK_EOF &&
            self->last_line_reported < lookahead.line_num) {
          fprintf(stdout,
                  "[PARSER ERROR, line Number: %d] The token %s for lexeme %s "
                  "does not "
                  "match the expected token %s\n",
                  lookahead.line_num, TOKEN_TO_STRING(lookahead.token),
                  lookahead.lexeme, TOKEN_TO_STRING(t.symbol.terminal));
          self->last_line_reported = lookahead.line_num;
        }
        CALL_NOARGS(s, pop);
        self->error_detected = true;
      }
    }
  }

  if (self->error_detected) {
    printf("Program is not syntactically correct\n");
  } else {
    printf("Program is syntactically correct\n");
  }

  free_stack(s);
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

parser_t* new_parser(grammar_t* g, parse_table_t* pt, lexer_t* lex) {
  parser_t* p           = calloc(1, sizeof(parser_t));

  p->grammar            = g;
  p->table              = pt;
  p->lexer              = lex;
  p->last_line_reported = -1;
  p->error_detected     = false;

  p->parse_grammar      = parser_parse;
  p->inorder_walk       = inorder_walk;
  p->call_destructor    = parser_destroy;

  return p;
}
