
#include "common.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static char peek(Lexer *lexer) {
    return lexer->source[lexer->position];
}

static char advance(Lexer *lexer) {
    char c = lexer->source[lexer->position];

    if (c != '\0') {
        lexer->position++;
    }

    return c;
}

static int match(Lexer *lexer, char expected) {
    if (peek(lexer) != expected) {
        return 0;
    }

    advance(lexer);
    return 1;
}

static Token make_token(
    Lexer *lexer,
    TokenType type,
    size_t start,
    size_t end
) {
    Token token;
    size_t length = end - start;

    if (length >= sizeof(token.lexeme)) {
        length = sizeof(token.lexeme) - 1;
    }

    token.type = type;
    memcpy(token.lexeme, lexer->source + start, length);
    token.lexeme[length] = '\0';
    token.line = lexer->line;

    return token;
}

static TokenType identifier_type(const char *text) {
    if (strcmp(text, "func") == 0) return TOKEN_FUNC;
    if (strcmp(text, "if") == 0) return TOKEN_IF;
    if (strcmp(text, "else") == 0) return TOKEN_ELSE;
    if (strcmp(text, "while") == 0) return TOKEN_WHILE;
    if (strcmp(text, "return") == 0) return TOKEN_RETURN;
    if (strcmp(text, "int") == 0) return TOKEN_INT;
    if (strcmp(text, "print") == 0) return TOKEN_PRINT;

    return TOKEN_IDENTIFIER;
}

void lexer_init(Lexer *lexer, const char *source) {
    lexer->source = source;
    lexer->position = 0;
    lexer->line = 1;
}

Token lexer_next_token(Lexer *lexer) {
    while (1) {
        char c = peek(lexer);

        if (c == ' ' || c == '\r' || c == '\t') {
            advance(lexer);
        } else if (c == '\n') {
            advance(lexer);
            lexer->line++;
        } else {
            break;
        }
    }

    size_t start = lexer->position;
    char c = advance(lexer);

    if (c == '\0') {
        return make_token(lexer, TOKEN_EOF, start, start);
    }

    if (isalpha((unsigned char)c) || c == '_') {
        while (isalnum((unsigned char)peek(lexer)) ||
               peek(lexer) == '_') {
            advance(lexer);
        }

        Token token = make_token(
            lexer, TOKEN_IDENTIFIER, start, lexer->position
        );

        token.type = identifier_type(token.lexeme);
        return token;
    }

    if (isdigit((unsigned char)c)) {
        while (isdigit((unsigned char)peek(lexer))) {
            advance(lexer);
        }

        return make_token(
            lexer, TOKEN_NUMBER, start, lexer->position
        );
    }

    switch (c) {
        case '+': return make_token(lexer, TOKEN_PLUS, start, lexer->position);
        case '-': return make_token(lexer, TOKEN_MINUS, start, lexer->position);
        case '*': return make_token(lexer, TOKEN_STAR, start, lexer->position);
        case '/': return make_token(lexer, TOKEN_SLASH, start, lexer->position);
        case '%': return make_token(lexer, TOKEN_PERCENT, start, lexer->position);

        case '=':
            return make_token(
                lexer,
                match(lexer, '=') ? TOKEN_EQUAL : TOKEN_ASSIGN,
                start, lexer->position
            );

        case '!':
            return make_token(
                lexer,
                match(lexer, '=') ? TOKEN_NOT_EQUAL : TOKEN_BANG,
                start, lexer->position
            );

        case '<':
            return make_token(
                lexer,
                match(lexer, '=') ? TOKEN_LESS_EQUAL : TOKEN_LESS,
                start, lexer->position
            );

        case '>':
            return make_token(
                lexer,
                match(lexer, '=') ? TOKEN_GREATER_EQUAL : TOKEN_GREATER,
                start, lexer->position
            );

        case '(':
            return make_token(lexer, TOKEN_LPAREN, start, lexer->position);
        case ')':
            return make_token(lexer, TOKEN_RPAREN, start, lexer->position);
        case '{':
            return make_token(lexer, TOKEN_LBRACE, start, lexer->position);
        case '}':
            return make_token(lexer, TOKEN_RBRACE, start, lexer->position);
        case ';':
            return make_token(lexer, TOKEN_SEMICOLON, start, lexer->position);
        case ',':
            return make_token(lexer, TOKEN_COMMA, start, lexer->position);

        default:
            return make_token(lexer, TOKEN_ERROR, start, lexer->position);
    }
}

const char *token_type_name(TokenType type) {
    switch (type) {
        case TOKEN_EOF: return "EOF";
        case TOKEN_ERROR: return "ERROR";
        case TOKEN_IDENTIFIER: return "IDENTIFIER";
        case TOKEN_NUMBER: return "NUMBER";

        case TOKEN_FUNC: return "FUNC";
        case TOKEN_IF: return "IF";
        case TOKEN_ELSE: return "ELSE";
        case TOKEN_WHILE: return "WHILE";
        case TOKEN_RETURN: return "RETURN";
        case TOKEN_INT: return "INT";
        case TOKEN_PRINT: return "PRINT";

        case TOKEN_PLUS: return "PLUS";
        case TOKEN_MINUS: return "MINUS";
        case TOKEN_STAR: return "STAR";
        case TOKEN_SLASH: return "SLASH";
        case TOKEN_PERCENT: return "PERCENT";

        case TOKEN_ASSIGN: return "ASSIGN";
        case TOKEN_EQUAL: return "EQUAL";
        case TOKEN_BANG: return "BANG";
        case TOKEN_NOT_EQUAL: return "NOT_EQUAL";
        case TOKEN_LESS: return "LESS";
        case TOKEN_LESS_EQUAL: return "LESS_EQUAL";
        case TOKEN_GREATER: return "GREATER";
        case TOKEN_GREATER_EQUAL: return "GREATER_EQUAL";

        case TOKEN_LPAREN: return "LEFT_PAREN";
        case TOKEN_RPAREN: return "RIGHT_PAREN";
        case TOKEN_LBRACE: return "LEFT_BRACE";
        case TOKEN_RBRACE: return "RIGHT_BRACE";
        case TOKEN_SEMICOLON: return "SEMICOLON";
        case TOKEN_COMMA: return "COMMA";

        default: return "UNKNOWN";
    }
}