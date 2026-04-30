#ifndef PARSER_H
#define PARSER_H

#include "table.h"
#include "../lexer/lexer.h"

#define MAX_STACK 4096  

typedef struct {
    int items[MAX_STACK];
    int top;
} ParserStack;

typedef struct {
    ParserStack stack;
    ParserTable *table;
    Lexer *lexer;
    int pos;
    int hasError;
} Parser;

Parser parserInit(Lexer *lexer, ParserTable *table);
int parserRun(Parser *parser);
void parserFree(Parser *parser);

#endif