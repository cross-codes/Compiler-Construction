#include "parser_t.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void expand_rule(parser_t* self,
                        parse_tree_node_t* parent_node,
                        int rule_id,
                        parse_state_stack_t* stack) {
  grammar_rule_t* rule = &self->grammar->productions[rule_id];

  if (rule->body_length == 1 && rule->body[0].symbol_type == TERMINAL &&
      rule->body[0].terminal == EPS) {
    parse_tree_node_t* eps_node = calloc(1, sizeof(parse_tree_node_t));
    eps_node->symbol            = rule->body[0];

    lexer_record_t eps_record;
    eps_record.token         = EPS;
    eps_record.lexeme        = strdup("eps");
    eps_record.line_num      = -1;
    eps_node->record         = eps_record;

    parent_node->first_child = eps_node;

    return;
  }

  // 2. Standard Rule Expansion
  parse_tree_node_t** children = NULL;
  if (rule->body_length > 0) {
    children = calloc(rule->body_length, sizeof(parse_tree_node_t*));
  }

  // Create children nodes
  for (size_t i = 0; i < rule->body_length; i++) {
    children[i]         = calloc(1, sizeof(parse_tree_node_t));
    children[i]->symbol = rule->body[i];

    if (i == 0) {
      parent_node->first_child = children[i];
    } else {
      children[i - 1]->next_sibling = children[i];
    }
  }

  // Push to stack in reverse order
  for (int i = rule->body_length - 1; i >= 0; i--) {
    stack_element_t elem;
    elem.symbol    = rule->body[i];
    elem.tree_node = children[i];
    CALL(stack, push, elem);
  }

  free(children);
}

static void panic(parser_t* self,
                  parse_state_stack_t* stack,
                  lexer_record_t* lookahead) {
  stack_element_t top_elem = CALL_NOARGS(stack, peek);
  int nt_id                = top_elem.symbol.non_terminal;

  int prod_num = CALL(self->table, get_rule, nt_id, lookahead->token);

  if (prod_num == PARSE_ERR) {
    if (self->last_line_reported < lookahead->line_num) {
      fprintf(stdout,
              "Line Number %d Error: Invalid token %s encountered with value "
              "%s stack top %s\n",
              lookahead->line_num, TOKEN_TO_STRING(lookahead->token),
              lookahead->lexeme, self->grammar->nt_dict->reverse_lookup[nt_id]);
      self->last_line_reported = lookahead->line_num;
    }

    *lookahead = CALL_NOARGS(self->lexer, next_record);
    prod_num = CALL(self->table, get_rule, nt_id, lookahead->token);
  }

  if (prod_num == PARSE_SYN) {
    if (lookahead->token != TK_EOF &&
        self->last_line_reported < lookahead->line_num) {
      fprintf(stdout,
              "Line Number %d Error: Invalid token %s encountered with value "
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
  parse_state_stack_t* s   = new_stack();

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
    stack_element_t t = CALL_NOARGS(s, peek);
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
                  "Line Number %d Error: The token %s for lexeme %s does not "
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

static void print_tree_helper(parser_t* self,
                              parse_tree_node_t* node,
                              parse_tree_node_t* parent,
                              FILE* fp) {
  if (node == NULL)
    return;

  print_tree_helper(self, node->first_child, node, fp);

  char lexeme[50]       = "-----";
  char current_node[50] = "";
  int line              = -1;
  char token_name[50]   = " ";
  char value[50]        = " ";
  char parent_node_sym[50];
  char is_leaf[10]     = "no";
  char node_symbol[50] = " ";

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

  fprintf(fp, "%-20s %-30s %-8d %-25s %-15s %-30s %-15s %-30s\n", lexeme,
          current_node, line, token_name, value, parent_node_sym, is_leaf,
          node_symbol);

  parse_tree_node_t* sibling =
      node->first_child ? node->first_child->next_sibling : NULL;
  while (sibling != NULL) {
    print_tree_helper(self, sibling, node, fp);
    sibling = sibling->next_sibling;
  }
}

static void parser_print_tree(parser_t* self,
                              parse_tree_node_t* root,
                              FILE* fp) {
  fprintf(fp, "%-20s %-30s %-8s %-25s %-15s %-30s %-15s %-30s\n", "lexeme",
          "currentNode", "line", "tokenName", "value", "parentNodeSymbol",
          "isLeaf", "nodeSymbol");
  print_tree_helper(self, root, NULL, fp);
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

  p->parse              = parser_parse;
  p->print_tree         = parser_print_tree;
  p->call_destructor    = parser_destroy;

  return p;
}
