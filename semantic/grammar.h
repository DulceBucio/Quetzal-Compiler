#ifndef GRAMMAR_H
#define GRAMMAR_H

typedef enum {
    NON_PROGRAM,
    NON_DEF_LIST,
    NON_DEF,
    NON_VAR_DEF,
    NON_VAR_LIST,
    NON_ID_LIST,
    NON_ID_LIST_CONT,
    NON_FUN_DEF,
    NON_PARAM_LIST,
    NON_VAR_DEF_LIST,
    NON_STMT_LIST,
    NON_STMT,
    NON_STMT_ASSIGN,
    NON_STMT_INCR,
    NON_STMT_DECR,
    NON_STMT_FUN_CALL,
    NON_FUN_CALL,
    NON_EXPR_LIST,
    NON_EXPR_LIST_CONT,
    NON_STMT_IF,
    NON_ELSE_IF_LIST,
    NON_ELSE,
    NON_STMT_LOOP,
    NON_STMT_BREAK,
    NON_STMT_RETURN,
    NON_STMT_EMPTY,
    NON_EXPR,
    NON_EXPR_OR,
    NON_EXPR_AND,
    NON_EXPR_COMP,
    NON_OP_COMP,
    NON_EXPR_REL,
    NON_OP_REL,
    NON_EXPR_ADD,
    NON_OP_ADD,
    NON_EXPR_MUL,
    NON_OP_MUL,
    NON_EXPR_UNARY,
    NON_OP_UNARY,
    NON_EXPR_PRIMARY,
    NON_ARRAY,
    NON_LIT,
    NON_COUNT    
} NonTerminal;

typedef struct {
    NonTerminal lhs;
    int rhsLength;
    const char *name;
} Rule;

extern Rule grammar[];
extern int grammarSize;

#endif