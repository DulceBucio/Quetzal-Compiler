#include "parser.h"
#include "grammar.h"
#include "table.h"
#include "token.h"

// operaciones para el stack
static void stackPush(ParserStack *stack, int value) {
    if (stack -> top >= MAX_STACK - 1) {
        fprintf(stderr, "ERROR: parser stack overflow\n");
        return;
    }

    stack->items[++stack->top] = value;
}

static int stackPop(ParserStack *stack) {
    if (stack->top < 0) {
        fprintf(stderr, "ERROR: parser stack underflow\n");
        return -1;
    }

    return stack -> items[stack -> top--];
}

static int stackTop(ParserStack *stack) {
    return stack -> items[stack -> top];
}

Parser parserInit(Lexer *lexer, ParserTable *table) {
    Parser parser;
    parser.lexer = lexer;
    parser.table = table;
    parser.pos = 0;
    parser.hasError = 0;
    parser.stack.top = -1;
    stackPush(&parser.stack, 0);

    return parser;
}

int parserRun(Parser *parser) {
    while (1) {
        Token token = parser->lexer->tokens[parser->pos];
        int lastState = stackTop(&parser->stack);
        Action action = parser->table->action[lastState][token.type];

        if (action.type == ACTION_SHIFT) {
            stackPush(&parser->stack, action.value);

            parser -> pos++;
        } else if (action.type == ACTION_REDUCE) {
            Rule rule = grammar[action.value];

            for (int i = 0; i < rule.rhsLength; i++) {
                stackPop(&parser->stack);
            }

            int topState = stackTop(&parser->stack);
            int nextState = parser->table->goTo[topState][rule.lhs];

            if (nextState == -1) {
                fprintf(stderr, "ERROR: syntax error at line %d col %d: unexpected token '%s'\n", token.line, token.col, token.value);
                parser->hasError = 1;
                return 0;
            }

            stackPush(&parser->stack, nextState);
        } else if (action.type == ACTION_ACCEPT) {
            return 1;
        } else {
            fprintf(stderr, "ERROR: syntax error at line %d col %d: unexpected token '%s'\n", token.line, token.col, token.value);
            parser->hasError = 1;
            return 0;
        }

    }
}

void parserFree(Parser *parser) {
    parser->stack.top = -1;
    parser->pos       = 0;
    parser->hasError  = 0;
}