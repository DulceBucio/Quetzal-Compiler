#ifndef LEXER_H
#define LEXER_H

#include "token.h"

typedef struct {
    const char *source;
    int left = 0, right = 0, line = 1;
} Lexer;

#endif