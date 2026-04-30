#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "parser.h"
#include "table.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }

    // abrir archivo
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        fprintf(stderr, "ERROR: Couldn not load .quetzal file '%s'", argv[1]);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    char *buffer = (char *)malloc(size + 1);
    if (!buffer) {
        fprintf(stderr, "ERROR: Out of memory\n");
        fclose(file);
        return 1;
    }

    fread(buffer, 1, size, file);
    buffer[size] = '\0';
    fclose(file);
    
    // lexer
    Lexer lexer = lexerInit(buffer);
    lexerTokenize(&lexer);
    
    printf("\n === EXTRACTING TOKENS === \n");

    for (int i = 0; i < lexer.tokenCount; i++) {
        Token *t = &lexer.tokens[i];
        printf("%-15s %-20s line %d, col %d\n", tokenTypeName(t->type), t->value, t->line, t->col);
    }

    // parser 
    ParserTable *table = tableLoad(argv[2]);
    if (!table) {
        fprintf(stderr, "ERROR: Could not load parsing table '%s'\n", argv[2]);
        lexerFree(&lexer);
        free(buffer);
        return 1;
    }

    Parser parser = parserInit(&lexer, table);

    printf("\n === RUNNING SEMANTIC ANALYSIS === \n");
    int result = parserRun(&parser);
    if (result) {
        printf("OK: Valid syntax\n");
    } else {
        printf("ERROR: Invalid syntax\n");
    }

    parserFree(&parser);
    tableFree(table);
    lexerFree(&lexer);
    free(buffer);
    return 0;
}