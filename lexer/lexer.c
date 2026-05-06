#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

bool isWhitespace(char c) {
    return (c == ' ' || c == '\n' || c == '\t' || c == '\r');
}

bool isDelimiter(char c) {
    return (isWhitespace(c)
        || c == '(' || c == ')'
        || c == '{' || c == '}'
        || c == '[' || c == ']'
        || c == ',' || c == ';'
        || c == '+' || c == '-'
        || c == '*' || c == '/'
        || c == '%' || c == '='
        || c == '<' || c == '>'
        || c == '!' || c == '"'
        || c == '\'' || c == '\0');
}

bool isSeparator(char c) {
    return c == '(' || c == ')'  
        || c == '{' || c == '}'
        || c == '[' || c == ']'
        || c == ',' || c == ';';
}

bool isOperator(char c) {
    return (c == '+' || c == '-'
        || c == '*' || c == '/'
        || c == '%' || c == '='
        || c == '<' || c == '>'
        || c == '!');
}

bool isKeyword(const char *str) {
    static const char *keywords[] = {
        "and", "or", "not",
        "if", "elif", "else",
        "loop", "break", "return",
        "var", "inc", "dec",
        "true", "false"
    };
    static const int count = sizeof(keywords) / sizeof(keywords[0]);

    for (int i = 0; i < count; i++) {
        if (strcmp(str, keywords[i]) == 0) return true;
    }
    return false;
}

bool isInteger(const char *str) {
    if (str == NULL || *str == '\0') return false;

    int i = 0;
    if (str[0] == '-') {
        if (str[1] == '\0') return false; 
        i = 1;
    }

    while (str[i] != '\0') {
        if (!isdigit((unsigned char)str[i])) return false;
        i++;
    }
    return true;
}

static TokenType getKeywordType(const char *str) {
    if (strcmp(str, "if")     == 0) return TOKEN_KW_IF;
    if (strcmp(str, "elif")   == 0) return TOKEN_KW_ELIF;
    if (strcmp(str, "else")   == 0) return TOKEN_KW_ELSE;
    if (strcmp(str, "loop")   == 0) return TOKEN_KW_LOOP;
    if (strcmp(str, "break")  == 0) return TOKEN_KW_BREAK;
    if (strcmp(str, "return") == 0) return TOKEN_KW_RETURN;
    if (strcmp(str, "var")    == 0) return TOKEN_KW_VAR;
    if (strcmp(str, "inc")    == 0) return TOKEN_KW_INC;
    if (strcmp(str, "dec")    == 0) return TOKEN_KW_DEC;
    if (strcmp(str, "and")    == 0) return TOKEN_KW_AND;
    if (strcmp(str, "or")     == 0) return TOKEN_KW_OR;
    if (strcmp(str, "not")    == 0) return TOKEN_KW_NOT;
    if (strcmp(str, "true")   == 0) return TOKEN_LIT_BOOL;
    if (strcmp(str, "false")  == 0) return TOKEN_LIT_BOOL;
    return TOKEN_ERROR;
}

static TokenType getOperatorType(const char *str) {
    if (strcmp(str, "+")  == 0) return TOKEN_PLUS;
    if (strcmp(str, "-")  == 0) return TOKEN_MINUS;
    if (strcmp(str, "*")  == 0) return TOKEN_STAR;
    if (strcmp(str, "/")  == 0) return TOKEN_SLASH;
    if (strcmp(str, "%")  == 0) return TOKEN_PERCENT;
    if (strcmp(str, "=")  == 0) return TOKEN_ASSIGN;
    if (strcmp(str, "==") == 0) return TOKEN_EQ;
    if (strcmp(str, "!=") == 0) return TOKEN_NEQ;
    if (strcmp(str, "<")  == 0) return TOKEN_LT;
    if (strcmp(str, ">")  == 0) return TOKEN_GT;
    if (strcmp(str, "<=") == 0) return TOKEN_LTE;
    if (strcmp(str, ">=") == 0) return TOKEN_GTE;
    return TOKEN_ERROR;
}

static TokenType getSeparatorType(char c) {
    switch (c) {
        case '(': return TOKEN_LPAREN;
        case ')': return TOKEN_RPAREN;
        case '{': return TOKEN_LBRACE;
        case '}': return TOKEN_RBRACE;
        case '[': return TOKEN_LBRACKET;
        case ']': return TOKEN_RBRACKET;
        case ',': return TOKEN_COMMA;
        case ';': return TOKEN_SEMICOLON;
        default:  return TOKEN_ERROR;
    }
}

const char *tokenTypeName(TokenType type) {
    switch (type) {
        case TOKEN_LIT_BOOL:   return "LIT_BOOL";
        case TOKEN_LIT_INT:    return "LIT_INT";
        case TOKEN_LIT_CHAR:   return "LIT_CHAR";
        case TOKEN_LIT_STRING: return "LIT_STRING";
        case TOKEN_KW_IF:      return "KW_IF";
        case TOKEN_KW_ELIF:    return "KW_ELIF";
        case TOKEN_KW_ELSE:    return "KW_ELSE";
        case TOKEN_KW_LOOP:    return "KW_LOOP";
        case TOKEN_KW_BREAK:   return "KW_BREAK";
        case TOKEN_KW_RETURN:  return "KW_RETURN";
        case TOKEN_KW_VAR:     return "KW_VAR";
        case TOKEN_KW_INC:     return "KW_INC";
        case TOKEN_KW_DEC:     return "KW_DEC";
        case TOKEN_KW_AND:     return "KW_AND";
        case TOKEN_KW_OR:      return "KW_OR";
        case TOKEN_KW_NOT:     return "KW_NOT";
        case TOKEN_PLUS:       return "PLUS";
        case TOKEN_MINUS:      return "MINUS";
        case TOKEN_STAR:       return "STAR";
        case TOKEN_SLASH:      return "SLASH";
        case TOKEN_PERCENT:    return "PERCENT";
        case TOKEN_ASSIGN:     return "ASSIGN";
        case TOKEN_EQ:         return "EQ";
        case TOKEN_NEQ:        return "NEQ";
        case TOKEN_LT:         return "LT";
        case TOKEN_GT:         return "GT";
        case TOKEN_LTE:        return "LTE";
        case TOKEN_GTE:        return "GTE";
        case TOKEN_LPAREN:     return "LPAREN";
        case TOKEN_RPAREN:     return "RPAREN";
        case TOKEN_LBRACE:     return "LBRACE";
        case TOKEN_RBRACE:     return "RBRACE";
        case TOKEN_LBRACKET:   return "LBRACKET";
        case TOKEN_RBRACKET:   return "RBRACKET";
        case TOKEN_COMMA:      return "COMMA";
        case TOKEN_SEMICOLON:  return "SEMICOLON";
        case TOKEN_IDENTIFIER:      return "IDENT";
        case TOKEN_EOF:        return "EOF";
        case TOKEN_ERROR:      return "ERROR";
        default:               return "UNKNOWN";
    }
}

char *lexerSlice(const char* str, int start, int end) {
    int subLength = end - start + 1;
    char* subStr = (char*)malloc((subLength + 1) * sizeof(char));
    strncpy(subStr, str + start, subLength);
    subStr[subLength] = '\0'; 
    return subStr;
}

void storeToken(Lexer *lexer, TokenType type, const char *value, int line, int col) {
    if (lexer->tokenCount >= MAX_TOKENS) {
        fprintf(stderr, "ERROR: token limit reached at line %d\n", line);
        return;
    }
    Token t;
    t.type  = type;
    t.value = strdup(value);
    t.line  = line;
    t.col   = col;
    lexer->tokens[lexer->tokenCount++] = t;
}

Lexer lexerInit(const char *source) {
    Lexer lexer;
    lexer.source = source;
    lexer.pos = 0;  
    lexer.line = 1;
    lexer.col = 1;
    lexer.tokenCount = 0;

    return lexer;
}

void lexerTokenize(Lexer *lexer) {
    const char *input = lexer -> source;
    int len = strlen(input);
    int left = 0, right = 0;
    int line = 1;
    int lineStart = 0;

    while (right <= len && left <= right) {
        // newline
        if (input[right] == '\n') {
            if (left != right) {
                char *sub = lexerSlice(input, left, right - 1);
                int tokenCol = left - lineStart + 1;
        
                if (isKeyword(sub)) {
                    storeToken(lexer, getKeywordType(sub), sub, line, tokenCol);
                } else if (isInteger(sub)) {
                    storeToken(lexer, TOKEN_LIT_INT, sub, line, tokenCol);
                } else if (!isdigit((unsigned char)sub[0]) && !isDelimiter(sub[0])) {
                    storeToken(lexer, TOKEN_IDENTIFIER, sub, line, tokenCol);
                } else {
                    storeToken(lexer, TOKEN_ERROR, sub, line, tokenCol);
                }
                free(sub);
            }
            
            line++;
            right++;
            left = right;
            lineStart = right;
            continue;
        }

        // whitespace
        if (isWhitespace(input[right]) && left == right) {
            right++;
            left = right;
            continue;
        }

        // no delimiter, extender hasta capturar todo el token
        if (!isDelimiter(input[right])) {
            right++;
            continue;
        }

        int tokenCol = left - lineStart + 1;
        if (left == right) {
            // comentario single line, NO GUARDA NADA, nomas avanza
            if (input[right] == '/' && input[right + 1] == '/') {
                right += 2;
                while (right < len && input[right] != '\n') {
                    right++;
                }
                left = right;
                continue;
            }
            // comentario multiline iwal
            else if (input[right] == '/' && input[right + 1] == '*') {
                right += 2;
                while (right < len - 1 && !(input[right] == '*' && input[right + 1] == '/')) {
                    if (input[right] == '\n') {
                        line++;
                        lineStart = right + 1;
                    }
                    right++;
                }       
                right += 2; // saltar */
                left = right;
                continue;
            }  

            // string
            else if (input[right] == '"') {
                int start = right++; // salta primer "
                while (right < len && input[right] != '"' && input[right] != '\n') {
                    if (input[right] == '\\' && right + 1 < len) right ++;
                    right++;
                }
                if (right < len && input[right] =='"') {
                    right++;
                    char *sub = lexerSlice(input, start, right - 1);
                    storeToken(lexer, TOKEN_LIT_STRING, sub, line, tokenCol);
                    free(sub);
                } else {
                    char *sub = lexerSlice(input, start, right-1);
                    storeToken(lexer, TOKEN_ERROR, sub, line, tokenCol);
                    free(sub);
                }

                left = right;
                continue;
            }

            // char
            else if (input[right] == '\'') {
                int start = right++; // saltar primer '
                if (right < len && input[right] == '\\') {
                    right++;
                    if (right < len && input[right] == 'u') {
                        right++; // saltar si es unicode character
                        for (int h = 0; h < 6 && right < len; h++) {
                            right++; // saltar 6 digitos hex
                        }
                    } else {
                        right++;
                    }
                } else if (right < len && input[right] != '\'') {
                    right++;
                }
                if (right < len && input[right] == '\'') {
                    right++;
                    char *sub = lexerSlice(input, start, right - 1);
                    storeToken(lexer, TOKEN_LIT_CHAR, sub, line, tokenCol);
                    free(sub);
                } else {
                    char *sub = lexerSlice(input, start, right - 1);
                    storeToken(lexer, TOKEN_ERROR, sub, line, tokenCol);
                    free(sub);
                }
                left = right;
                continue;
            }

            // entero negativo 
            if (input[right] == '-' && right + 1 < len && isdigit((unsigned char)input[right + 1])) {
                right++;
                while (right < len && isdigit((unsigned char)input[right])) {
                    right++;
                } 
                char *sub = lexerSlice(input, left, right - 1);
                storeToken(lexer, TOKEN_LIT_INT, sub, line, tokenCol);
                free(sub);
                left = right;
                continue;
            }

            // operadores dobles
            if (right + 1 < len) {
                char op2[3] = { input[right], input[right+1], '\0' };
                TokenType t = getOperatorType(op2);
                if (t != TOKEN_ERROR) {
                    storeToken(lexer, t, op2, line, tokenCol);
                    right += 2;
                    left = right;
                    continue;
                }
            }

            // operadores simples 
            if (isOperator(input[right])) {
                char op1[2] = { input[right], '\0' };
                storeToken(lexer, getOperatorType(op1), op1, line, tokenCol);
                right++;
                left = right;
                continue;
            }

            // separator
            if (isSeparator(input[right])) {
                char sep[2] = { input[right], '\0' };
                storeToken(lexer, getSeparatorType(input[right]), sep, line, tokenCol);
                right++;
                left = right;
                continue;
            }

            // eof
            if (input[right] == '\0') {
                storeToken(lexer, TOKEN_EOF, "", line, tokenCol);
                return;
            }

            // no reconocido
            char bad[2] = { input[right], '\0' };
            storeToken(lexer, TOKEN_ERROR, bad, line, tokenCol);
            right++;
            left = right;
            continue;
        }

        else if ((isDelimiter(input[right]) && left != right) || (right == len && left != right)) {
            char *sub = lexerSlice(input, left, right - 1);
            int tokenCol = left - lineStart + 1;

            if (isKeyword(sub)) {
                storeToken(lexer, getKeywordType(sub), sub, line, tokenCol);
            } else if (isInteger(sub)) {
                storeToken(lexer, TOKEN_LIT_INT, sub, line, tokenCol);
            } else if (!isdigit((unsigned char)sub[0]) && !isDelimiter(sub[0])) {
                storeToken(lexer, TOKEN_IDENTIFIER, sub, line, tokenCol);
            } else {
                storeToken(lexer, TOKEN_ERROR, sub, line, tokenCol);
            }

            free(sub);
            left = right;
        }
    }

    if (lexer->tokenCount == 0 || lexer->tokens[lexer->tokenCount-1].type != TOKEN_EOF) {
        storeToken(lexer, TOKEN_EOF, "", line, 0); 
    }
}   

void lexerFree(Lexer *lexer) {
    for (int i = 0; i < lexer -> tokenCount; i++) {
        free(lexer->tokens[i].value);
        lexer->tokens[i].value = NULL;
    }

    lexer->tokenCount=0;
}