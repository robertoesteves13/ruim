#ifndef UI_COMPILER
#define UI_COMPILER

#include "internal/reader.h"
#include "internal/utils.h"

typedef enum {
  TOKEN_IDENTIFIER,
  TOKEN_KEYWORD,
  TOKEN_NUMBER,
  TOKEN_STRING,
  TOKEN_OPERATOR
} TokenType;

typedef struct {
  TokenType type;
  String value;
} Token;

#define __string_cast(charp) {sizeof(charp), charp}

static Token SYMBOL_LIST[] = {
    {TOKEN_OPERATOR, __string_cast("|>")},
    {TOKEN_OPERATOR, __string_cast("||")},
    {TOKEN_OPERATOR, __string_cast("&&")},
    {TOKEN_OPERATOR, __string_cast("//")},
    {TOKEN_OPERATOR, __string_cast(":=")},
    {TOKEN_OPERATOR, __string_cast(">=")},
    {TOKEN_OPERATOR, __string_cast("<=")},
    {TOKEN_OPERATOR, __string_cast(">")},
    {TOKEN_OPERATOR, __string_cast("<")},
    {TOKEN_OPERATOR, __string_cast("[")},
    {TOKEN_OPERATOR, __string_cast("]")},
    {TOKEN_OPERATOR, __string_cast("{")},
    {TOKEN_OPERATOR, __string_cast("}")},
    {TOKEN_OPERATOR, __string_cast("(")},
    {TOKEN_OPERATOR, __string_cast(")")},
    {TOKEN_OPERATOR, __string_cast("*")},
    {TOKEN_OPERATOR, __string_cast("+")},
    {TOKEN_OPERATOR, __string_cast("-")},
    {TOKEN_OPERATOR, __string_cast("=")},
    {TOKEN_OPERATOR, __string_cast("/")},
    {TOKEN_OPERATOR, __string_cast(";")},
    {TOKEN_OPERATOR, __string_cast("@")},
    {TOKEN_OPERATOR, __string_cast("^")},
    {TOKEN_OPERATOR, __string_cast("$")},
    {TOKEN_OPERATOR, __string_cast("&")},
    {TOKEN_OPERATOR, __string_cast("|")},
    {TOKEN_OPERATOR, __string_cast(".")},
    {TOKEN_OPERATOR, __string_cast(",")},
    {TOKEN_KEYWORD, __string_cast("let")},
    {TOKEN_KEYWORD, __string_cast("package")},
    {TOKEN_KEYWORD, __string_cast("import")},
};

#define SYMBOL_COUNT (sizeof(SYMBOL_LIST) / sizeof(Token))

typedef struct {
  Arena *arena;
  u32 size;
  Token *list;
} TokenList;

TokenList tokenize_list(Arena *arena, Reader *reader);

#endif
