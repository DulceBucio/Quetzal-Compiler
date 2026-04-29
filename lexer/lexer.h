#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_TOKENS 4096

typedef struct {
    const char *source;
    int pos;
    int line;
    int col;
    Token tokens[MAX_TOKENS];
    int tokenCount;
} Lexer;

Lexer lexerInit(const char *source);
void lexerTokenize(Lexer *lexer);
void lexerFree(Lexer *lexer);

// token classifiers & helpers
bool isWhitespace(char c);
bool isDelimiter(char c);
bool isSeparator(char c);
bool isKeyword(const char *str);
bool isInteger(const char* str);

void storeToken(Lexer *lexer, TokenType type, const char *value, int line, int col);
char *lexerSlice(const char *str, int start, int end);

#endif