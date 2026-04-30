#ifndef TABLE_H
#define TABLE_H

#include "grammar.h"
#include "../lexer/lexer.h"

#define MAX_STATES 512

typedef enum {
    ACTION_SHIFT,
    ACTION_REDUCE,
    ACTION_ACCEPT,
    ACTION_ERROR
} ActionType;

typedef struct {
    ActionType type;
    int value;
} Action;

typedef struct {
    Action action[MAX_STATES][TOKEN_ERROR + 1];
    int goTo[MAX_STATES][NON_COUNT];
} ParserTable;

ParserTable *tableLoad(const char *filepath);
void tableFree(ParserTable *table);

ParserTable *tableLoad(const char *filepath);
#endif