#include <string.h>

#include "internal/compiler.h"
#include "internal/reader.h"

TokenList token_list_new(Arena *arena, u64 capacity) {
  TokenList list;
  list.arena = arena;
  list.size = 0;
  list.list = arena_array(arena, Token, capacity);

  return list;
}

void token_list_insert(TokenList *self, Token *token) {
  memcpy(&(self->list[self->size++]), token, sizeof(Token));
}

int token_compare(String *slice, Token *token) {
  u32 i;
  for (i = 0; i < SYMBOL_COUNT; ++i) {
    if (string_compare(slice, &(SYMBOL_LIST[i].value)) == 0) {
      *token = SYMBOL_LIST[i];
      return 1;
    }
  }

  return 0;
}

int token_whitespace(String *slice, Token *token) {
  switch (slice->buf[slice->size]) {
  case ' ':
  case '\t':
  case '\n':
    token->type = TOKEN_IDENTIFIER;
    string_copy(&token->value, slice);
    return 1;
  default:
    return 0;
  }
}

int tokenize(String slice, Token *token) {
  if (token_compare(&slice, token)) {
    return 1;
  }

  if (token_whitespace(&slice, token)) {
    return 1;
  }

  return 0;
}

TokenList tokenize_list(Arena *arena, Reader *reader) {
  u32 start = 0, end = 1, count = 0;
  String slice;
  Token token;
  TokenList list;

  memset(&token, 0, sizeof(token));

  reader_reset(reader);
  list = token_list_new(arena, 128); /* TODO: Temporary value */
  count = 0;

  /* Process tokens */
  do {
    slice.size = end - start;
    slice.buf = &(reader->buffer[start]);

    if (tokenize(slice, &token)) {
      memcpy(&(list.list[count++]), &token, sizeof(token));
      start = end;
      end += 1;
    }

    end++;
  } while (!reader_advance(reader, &start, &end));

  return list;
}
