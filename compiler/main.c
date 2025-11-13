#define UTILS_IMPLEMENTATION
#include "internal/utils.h"

#include "internal/compiler.h"
#include "internal/reader.h"

typedef enum compiler_flags {
  None = 0,
  EmitTokens = 1 << 0,
  PrintStdout = 1 << 1
} CompilerFlags;

static u64 bitwise_flags = 0;

CompilerFlags ParseFlags(int argc, char **argv) {
  int i;

  for (i = 0; i < argc; i += 1) {
    if (strcmp(argv[i], "-t") == 0) {
      bitwise_flags += EmitTokens;
    } else if (strcmp(argv[i], "-p") == 0) {
      bitwise_flags += PrintStdout;
    }
  }

  return None;
}

int main(int argc, char **argv) {
  Arena *arena;
  Reader *reader;
  char *input;
  TokenList tokens;
  int i;

  if (argc == 1) {
    printf("Usage: %s [-t|-p] file\n", argv[0]);
  }

  ParseFlags(argc, argv);

  arena = arena_init();
  input = argv[argc - 1];

  reader = reader_open(arena, input, 8192);
  tokens = tokenize_list(arena, reader);

  printf("Token count: %d\n", tokens.size);
  for (i = 0; i < tokens.size; ++i) {
    string_println(tokens.list[i].value);
  }

  return 0;
}
