#include "grammar_dict.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t hash(const char* str) {
  unsigned int byte, crc, mask;
  int i = 0, j;
  crc   = 0xFFFFFFFF;
  while (str[i] != 0) {
    byte = str[i];
    crc  = crc ^ byte;
    for (j = 7; j >= 0; j--) {
      mask = -(crc & 1);
      crc  = (crc >> 1) ^ (0xEDB88320 & mask);
    }
    i = i + 1;
  }
  return ~crc;
}

static int dict_get_or_insert(grammar_dict_t* self, const char* lexeme) {
  uint32_t idx               = hash(lexeme) % GRAMMAR_HASH_SIZE;
  grammar_dict_entry_t* curr = self->buckets[idx];

  while (curr != NULL) {
    if (strcmp(curr->lexeme, lexeme) == 0) {
      return curr->id;
    }
    curr = curr->next;
  }

  if (self->num_non_terminals >= NUM_NONTERMINALS) {
    fprintf(stderr, "More than expected nonterminals detected");
    exit(EXIT_FAILURE);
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

static int dict_lookup(grammar_dict_t* self, const char* lexeme) {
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

static void dict_populate_from_file(grammar_dict_t* self,
                                    const char* filepath) {
  FILE* fp = fopen(filepath, "r");
  if (!fp) {
    perror("Failed to open grammar file for dictionary population");
    exit(EXIT_FAILURE);
  }

  char word[128];
  while (fscanf(fp, "%127s", word) == 1) {
    if (word[0] == '<') {
      self->get_or_insert(self, word);
    }
  }

  fclose(fp);
}

static void dict_destroy(grammar_dict_t* self) {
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

  dict->get_or_insert      = dict_get_or_insert;
  dict->lookup             = dict_lookup;
  dict->populate_from_file = dict_populate_from_file;
  dict->destroy            = dict_destroy;

  return dict;
}
