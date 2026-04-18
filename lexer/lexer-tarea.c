#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

struct Token {
    char *type;
    char *value;
    int line;
};

struct Token tokens[1000];
int tokenCount = 0;

bool isDelimiter(char str) {
    return (str == ' ' || str == '\n' || str == '\t' || str == '+' 
    || str == '-' || str == '*' || str == '/' || str == '<' 
    || str == '>' || str == '%' || str == '(' || str == ')'
    || str == '{' || str == '}' || str == '[' || str == ']'
    || str == ',' || str == ';' || str == '=' || str == '!');
};

bool isOperator(char str) {
    return (str == '<' || str == '>' || str == '+' || str == '-' 
    || str == '*' || str == '/' || str == '%' || str == '='
    || str == '!');
};

bool isValidIdentifier(char* str) {
    return (!isdigit(str[0]) && !isDelimiter(str[0]));
};

bool isKeyword(char* str) {
    const char* keywords[] = {
        "and", "false", "or", "break", "if", "return", "dec", "inc", "true",
        "elif", "loop", "var", "else", "not"
    };

    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return true;
        }
    }
    return false;
};

bool isInteger(char* str) {
    if (str == NULL || *str == '\0') {
        return false;
    }

    int i = 0;
    while (isdigit(str[i])) {
        i++;
    }
    return str[i] == '\0';
};

void storeToken(char* type, char* value, int line) {
    struct Token newToken;

    newToken.type = strdup(type);
    newToken.value = strdup(value);
    newToken.line = line;

    tokens[tokenCount++] = newToken;
};

char* getSubstring(char* str, int start, int end) {
    int subLength = end - start + 1;
    char* subStr = (char*)malloc((subLength + 1) * sizeof(char));
    strncpy(subStr, str + start, subLength);
    subStr[subLength] = '\0'; // terminar strings siempre así   
    return subStr;
};

int identifyToken(char* input) {
    int left = 0, right = 0, line = 1;
    int len = strlen(input);

    // recorre el string mientras right, el explorador, no haya llegado al final y que left siga siendo como el ancla
    while (right <= len && left <= right) {
        // calcular línea contando el salto de línea
        if (input[right] == '\n') {
            line++;
            right++;
            left = right;
        }

        else if (!isDelimiter(input[right]))
            // si no lo es, mueve para seguir buscando
            right++;

        // delimitador aislado 
        else if (isDelimiter(input[right]) && left == right) {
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
                    if (input[right] == '\n') line++;
                    right++;
                }
            
                right += 2; // saltar */
                left = right;
                continue;
            }
            // número negativo y prevenir seg fault porque se acaben los carácteres
            else if (input[right] == '-' && right + 1 < len && isdigit(input[right + 1])) {
                int temp = right + 1;
                while (isdigit(input[temp])) {
                    temp++;
                }
                        
                char* subStr = getSubstring(input, right, temp - 1);
                storeToken("INTEGER", subStr, line);
                        
                right = temp;
                left = right;
                continue;
            }

            // caso operadores dobles
            else if (
                (input[right] == '=' && input[right + 1] == '=') ||
                (input[right] == '!' && input[right + 1] == '=') ||
                (input[right] == '<' && input[right + 1] == '=') ||
                (input[right] == '>' && input[right + 1] == '=')
            ) {
                char op[3]; // guardar char*, no char
                op[0] = input[right];
                op[1] = input[right+1];
                op[2] = '\0';
                storeToken("OPERATOR", op, line);
                right += 2;
                left = right;
                continue; // sino vuelve a procesar el este coso y lo hace invalid identifier
            }

            // operadores de un solo carácter
            else if (isOperator(input[right])) {
                char op[2];
                op[0] = input[right];
                op[1] = '\0';
                storeToken("OPERATOR", op, line);
                right++;
                left = right;
                continue;
            }

            else {
                right++;
                left = right;
            }
        }

        // es delimitador y ya tiene "encerrada" a un token pq left no es igual que right o llega al final del string
        else if ((isDelimiter(input[right]) && left != right) || (right == len && left != right)) {
            char* subStr = getSubstring(input, left, right - 1);

            if (isKeyword(subStr)) {
                storeToken("KEYWORD", subStr, line);
            }

            else if (isInteger(subStr)) {
                storeToken("INTEGER", subStr, line);
            }

            else if (isValidIdentifier(subStr)) {
                storeToken("IDENTIFIER", subStr, line);
            }

            else if (!isValidIdentifier(subStr)) {
                storeToken("INVALID IDENTIFIER", subStr, line);
            }
            left = right;
        }
    }

    return 0;
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usando: %s <archivo>\n", argv[0]);
        return 1;
    }
    
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "No se pudo abrir el archivo\n");
        return 1;
    }

    // obtener tamaño del archivo
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    // reservar memoria
    char* buffer = (char*)malloc(size + 1);
    if (buffer == NULL) {
        fprintf(stderr, "Error de memoria.\n");
        fclose(file);
        return 1;
    }

    fread(buffer, 1, size, file);
    buffer[size] = '\0';

    fclose(file);

    identifyToken(buffer);

    for (int i = 0; i < tokenCount; i++) {
        printf("Token: %-15s Valor: %-10s Línea: %d\n",
               tokens[i].type,
               tokens[i].value,
               tokens[i].line);
    }

    free(buffer);

    return 0;
}

