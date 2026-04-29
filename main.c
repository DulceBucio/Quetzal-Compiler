#include <stdio.h>
#include <stdlib.h>
#include "./lexer/lexer.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }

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
    
    Lexer lexer = lexerInit(buffer);
    lexerTokenize(&lexer);

    for (int i = 0; i < lexer.tokenCount; i++) {
        Token *t = &lexer.tokens[i];
        printf("%-15s %-20s line %d, col %d\n", tokenTypeName(t->type), t->value, t->line, t->col);
    }

    lexerFree(&lexer);
    free(buffer);
    return 0;
}