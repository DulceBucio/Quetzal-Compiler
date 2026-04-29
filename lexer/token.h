#ifndef TOKEN_H
#define TOKEN_H

typedef enum {
    // Literals
    TOKEN_LIT_BOOL,
    TOKEN_LIT_INT,
    TOKEN_LIT_CHAR,
    TOKEN_LIT_STRING,

    // Keywords
    TOKEN_KW_IF,
    TOKEN_KW_ELIF,
    TOKEN_KW_ELSE,
    TOKEN_KW_LOOP,
    TOKEN_KW_BREAK,
    TOKEN_KW_RETURN,
    TOKEN_KW_VAR,
    TOKEN_KW_INC,
    TOKEN_KW_DEC,
    TOKEN_KW_AND,
    TOKEN_KW_OR,
    TOKEN_KW_NOT,

    // Operators
    TOKEN_ASSIGN,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_PERCENT,
    TOKEN_EQ,         // ==
    TOKEN_NEQ,        // !=
    TOKEN_LT,         // 
    TOKEN_GT,         // >
    TOKEN_LTE,        // <=
    TOKEN_GTE,        // >=

    // Separators
    TOKEN_LPAREN,     // (
    TOKEN_RPAREN,     // )
    TOKEN_LBRACE,     // {
    TOKEN_RBRACE,     // }
    TOKEN_LBRACKET,   // [
    TOKEN_RBRACKET,   // ]
    TOKEN_COMMA,      // ,
    TOKEN_SEMICOLON,  // ;

    TOKEN_IDENTIFIER,
    TOKEN_EOF,
    TOKEN_ERROR
} TokenType;

typedef struct {
    TokenType type;
    char *value;    
    int line;
    int col;
} Token;

const char *tokenTypeName(TokenType type);

#endif