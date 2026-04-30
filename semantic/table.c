#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "table.h"

#define MAX_COLS 256    
#define MAX_LINES 8192

typedef enum {
    COL_SKIP,
    COL_TERMINAL,
    COL_NONTERMINAL
} ColType;

typedef struct {
    ColType type;
    int index;
} ColInfo;

static TokenType tokenTypeFromString(const char *str) {
    if (strcmp(str, "var")      == 0) return TOKEN_KW_VAR;
    if (strcmp(str, ";")        == 0) return TOKEN_SEMICOLON;
    if (strcmp(str, "id")       == 0) return TOKEN_IDENTIFIER;
    if (strcmp(str, ",")        == 0) return TOKEN_COMMA;
    if (strcmp(str, "(")        == 0) return TOKEN_LPAREN;
    if (strcmp(str, ")")        == 0) return TOKEN_RPAREN;
    if (strcmp(str, "{")        == 0) return TOKEN_LBRACE;
    if (strcmp(str, "}")        == 0) return TOKEN_RBRACE;
    if (strcmp(str, "=")        == 0) return TOKEN_ASSIGN;
    if (strcmp(str, "inc")      == 0) return TOKEN_KW_INC;
    if (strcmp(str, "dec")      == 0) return TOKEN_KW_DEC;
    if (strcmp(str, "if")       == 0) return TOKEN_KW_IF;
    if (strcmp(str, "elif")     == 0) return TOKEN_KW_ELIF;
    if (strcmp(str, "else")     == 0) return TOKEN_KW_ELSE;
    if (strcmp(str, "loop")     == 0) return TOKEN_KW_LOOP;
    if (strcmp(str, "break")    == 0) return TOKEN_KW_BREAK;
    if (strcmp(str, "return")   == 0) return TOKEN_KW_RETURN;
    if (strcmp(str, "or")       == 0) return TOKEN_KW_OR;
    if (strcmp(str, "and")      == 0) return TOKEN_KW_AND;
    if (strcmp(str, "==")       == 0) return TOKEN_EQ;
    if (strcmp(str, "!=")       == 0) return TOKEN_NEQ;
    if (strcmp(str, "<")        == 0) return TOKEN_LT;
    if (strcmp(str, "<=")       == 0) return TOKEN_LTE;
    if (strcmp(str, ">")        == 0) return TOKEN_GT;
    if (strcmp(str, ">=")       == 0) return TOKEN_GTE;
    if (strcmp(str, "+")        == 0) return TOKEN_PLUS;
    if (strcmp(str, "-")        == 0) return TOKEN_MINUS;
    if (strcmp(str, "*")        == 0) return TOKEN_STAR;
    if (strcmp(str, "/")        == 0) return TOKEN_SLASH;
    if (strcmp(str, "%")        == 0) return TOKEN_PERCENT;
    if (strcmp(str, "not")      == 0) return TOKEN_KW_NOT;
    if (strcmp(str, "[")        == 0) return TOKEN_LBRACKET;
    if (strcmp(str, "]")        == 0) return TOKEN_RBRACKET;
    if (strcmp(str, "lit-bool") == 0) return TOKEN_LIT_BOOL;
    if (strcmp(str, "lit-int")  == 0) return TOKEN_LIT_INT;
    if (strcmp(str, "lit-char") == 0) return TOKEN_LIT_CHAR;
    if (strcmp(str, "lit-str")  == 0) return TOKEN_LIT_STRING;
    if (strcmp(str, "$")        == 0) return TOKEN_EOF;
    return -1; 
}

static NonTerminal nonTerminalFromString(const char *str) {
    if (strcmp(str, "PROGRAM'")       == 0) return -1;
    if (strcmp(str, "PROGRAM")        == 0) return NON_PROGRAM;
    if (strcmp(str, "DEF-LIST")       == 0) return NON_DEF_LIST;
    if (strcmp(str, "DEF")            == 0) return NON_DEF;
    if (strcmp(str, "VAR-DEF")        == 0) return NON_VAR_DEF;
    if (strcmp(str, "VAR-LIST")       == 0) return NON_VAR_LIST;
    if (strcmp(str, "ID-LIST")        == 0) return NON_ID_LIST;
    if (strcmp(str, "ID-LIST-CONT")   == 0) return NON_ID_LIST_CONT;
    if (strcmp(str, "FUN-DEF")        == 0) return NON_FUN_DEF;
    if (strcmp(str, "PARAM-LIST")     == 0) return NON_PARAM_LIST;
    if (strcmp(str, "VAR-DEF-LIST")   == 0) return NON_VAR_DEF_LIST;
    if (strcmp(str, "STMT-LIST")      == 0) return NON_STMT_LIST;
    if (strcmp(str, "STMT")           == 0) return NON_STMT;
    if (strcmp(str, "STMT-ASSIGN")    == 0) return NON_STMT_ASSIGN;
    if (strcmp(str, "STMT-INCR")      == 0) return NON_STMT_INCR;
    if (strcmp(str, "STMT-DECR")      == 0) return NON_STMT_DECR;
    if (strcmp(str, "STMT-FUN-CALL")  == 0) return NON_STMT_FUN_CALL;
    if (strcmp(str, "FUN-CALL")       == 0) return NON_FUN_CALL;
    if (strcmp(str, "EXPR-LIST")      == 0) return NON_EXPR_LIST;
    if (strcmp(str, "EXPR-LIST-CONT") == 0) return NON_EXPR_LIST_CONT;
    if (strcmp(str, "STMT-IF")        == 0) return NON_STMT_IF;
    if (strcmp(str, "ELSE-IF-LIST")   == 0) return NON_ELSE_IF_LIST;
    if (strcmp(str, "ELSE")           == 0) return NON_ELSE;
    if (strcmp(str, "STMT-LOOP")      == 0) return NON_STMT_LOOP;
    if (strcmp(str, "STMT-BREAK")     == 0) return NON_STMT_BREAK;
    if (strcmp(str, "STMT-RETURN")    == 0) return NON_STMT_RETURN;
    if (strcmp(str, "STMT-EMPTY")     == 0) return NON_STMT_EMPTY;
    if (strcmp(str, "EXPR")           == 0) return NON_EXPR;
    if (strcmp(str, "EXPR-OR")        == 0) return NON_EXPR_OR;
    if (strcmp(str, "EXPR-AND")       == 0) return NON_EXPR_AND;
    if (strcmp(str, "EXPR-COMP")      == 0) return NON_EXPR_COMP;
    if (strcmp(str, "OP-COMP")        == 0) return NON_OP_COMP;
    if (strcmp(str, "EXPR-REL")       == 0) return NON_EXPR_REL;
    if (strcmp(str, "OP-REL")         == 0) return NON_OP_REL;
    if (strcmp(str, "EXPR-ADD")       == 0) return NON_EXPR_ADD;
    if (strcmp(str, "OP-ADD")         == 0) return NON_OP_ADD;
    if (strcmp(str, "EXPR-MUL")       == 0) return NON_EXPR_MUL;
    if (strcmp(str, "OP-MUL")         == 0) return NON_OP_MUL;
    if (strcmp(str, "EXPR-UNARY")     == 0) return NON_EXPR_UNARY;
    if (strcmp(str, "OP-UNARY")       == 0) return NON_OP_UNARY;
    if (strcmp(str, "EXPR-PRIMARY")   == 0) return NON_EXPR_PRIMARY;
    if (strcmp(str, "ARRAY")          == 0) return NON_ARRAY;
    if (strcmp(str, "LIT")            == 0) return NON_LIT;
    return -1;  // not a non-terminal
}


static int splitCSV(char *line, char **cols, int maxCols) {
    int count = 0;
    char *ptr = line;

    while (count < maxCols) {
        if (*ptr == '"') {
            ptr++;                          
            cols[count++] = ptr;
            while (*ptr && *ptr != '"') ptr++; 
            if (*ptr == '"') *ptr++ = '\0';
            if (*ptr == ',') ptr++;         
        } else {
            cols[count++] = ptr;
            ptr = strchr(ptr, ',');
            if (!ptr) break;
            *ptr = '\0';
            ptr++;
        }
    }
    return count;
}

ParserTable *tableLoad(const char *filepath) {
    FILE *lr1 = fopen(filepath, "r");
    if (!lr1) {
        fprintf(stderr, "error: no se puede abrir el archivo\n");
        return NULL;
    }

    ParserTable *t = calloc(1, sizeof(ParserTable));
    if (!t) {
        fclose(lr1);
        return NULL;
    }

    for (int s = 0; s < MAX_STATES; s++) {
        for (int token = 0; token <= TOKEN_ERROR; token++) {
            t -> action[s][token].type = ACTION_ERROR;
        }
    }

    for (int s = 0; s < MAX_STATES; s++) {
        for (int nt = 0; nt < NON_COUNT; nt++) {
            t -> goTo[s][nt] = -1;
        }
    }

    char line[MAX_LINES];
    char *cols[MAX_COLS];
    ColInfo colMap[MAX_COLS];
    int colCount = 0;
    int rowIndex = 0;


    for (int i = 0; i < MAX_COLS; i++){
        colMap[i].type = COL_SKIP;
        colMap[i].index = -1;
    }

    while (fgets(line, sizeof(line), lr1)) {
        line[strcspn(line, "\r\n")] = '\0';
        colCount = splitCSV(line, cols, MAX_COLS);

        // saltar headers del csv
        if (rowIndex == 0 || rowIndex == 1) {
            rowIndex++;
            continue;
        }

        if (rowIndex == 2) {
            for (int c = 0; c < colCount; c++) {
                if (c == 0) continue;

                // verifica si es terminal
                int token = tokenTypeFromString(cols[c]);
                if (token != -1) {
                    colMap[c].type = COL_TERMINAL;
                    colMap[c].index = token;
                    continue;
                }

                // si no, debe ser no terminal
                int nt = nonTerminalFromString(cols[c]);
                if (nt != -1) {
                    colMap[c].type = COL_NONTERMINAL;
                    colMap[c].index = nt;
                }
            }

            rowIndex++;
            continue;
        }

        if (colCount == 0 || cols[0][0] == '\0') {
            rowIndex++;
            continue;
        }

        int state = atoi(cols[0]);

        for (int c = 1; c < colCount; c++) {
            char *cell = cols[c];
            if (cell[0] == '\0') continue;

            if (colMap[c].type == COL_TERMINAL) {
                int token = colMap[c].index;
                Action *a = &t -> action[state][token];

                if (strcmp(cell, "acc") == 0) {
                    a -> type = ACTION_ACCEPT;
                    a -> value = 0;
                } else if (cell[0] == 's') {
                    a -> type = ACTION_SHIFT;
                    a -> value = atoi(cell + 1);
                } else  if (cell[0] == 'r') {
                    a -> type = ACTION_REDUCE;
                    a -> value = atoi(cell + 1);
                }
            } else if (colMap[c].type == COL_NONTERMINAL) {
                int nt = colMap[c].index;
                t -> goTo[state][nt] = atoi(cell);
            }
        }
        rowIndex++;
    }

    fclose(lr1);
    return t;
}

void tableFree(ParserTable *table) {
    free(table);
}