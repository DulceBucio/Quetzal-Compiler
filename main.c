#include <stdio.h>
#include <stdlib.h>
#include "./lexer/lexer.h"
#include "./semantic/parser.h"
#include "./semantic/table.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }

    // abrir archivo
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        fprintf(stderr, "error: no se pudo abrir el archivo: '%s'", argv[1]);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    char *buffer = (char *)malloc(size + 1);
    if (!buffer) {
        fprintf(stderr, "error: sin memoria\n");
        fclose(file);
        return 1;
    }

    fread(buffer, 1, size, file);
    buffer[size] = '\0';
    fclose(file);
    
    // lexer
    Lexer lexer = lexerInit(buffer);
    lexerTokenize(&lexer);

    for (int i = 0; i < lexer.tokenCount; i++) {
        Token *t = &lexer.tokens[i];
        printf("%-15s %-20s line %d, col %d\n", tokenTypeName(t->type), t->value, t->line, t->col);
    }

    // parser 
    ParserTable *table = tableLoad(argv[2]);
    if (!table) {
        fprintf(stderr, "error: no se pudo cargar la tabla '%s'\n", argv[2]);
        lexerFree(&lexer);
        free(buffer);
        return 1;
    }
    Action a = table->action[0][TOKEN_IDENTIFIER];

    Parser parser = parserInit(&lexer, table);

    printf("action[0][TOKEN_IDENTIFIER=%d]: kind=%d value=%d\n",
        TOKEN_IDENTIFIER,
        table->action[0][TOKEN_IDENTIFIER].type,
        table->action[0][TOKEN_IDENTIFIER].value);
    printf("action[0][TOKEN_KW_VAR=%d]: kind=%d value=%d\n",
        TOKEN_KW_VAR,
        table->action[0][TOKEN_KW_VAR].type,
        table->action[0][TOKEN_KW_VAR].value);
    int result = parserRun(&parser);
    if (result) {
        printf("Sintaxis valida\n");
    } else {
        printf("Error: Sintaxis invalida\n");
    }

    parserFree(&parser);
    tableFree(table);
    lexerFree(&lexer);
    free(buffer);
    return 0;
}