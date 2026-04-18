#ifndef TOKEN_H
#define TOKEN_H

typedef struct {
    char *type;
    char *value;
    int line;
} Token;

#endif