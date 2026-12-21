
#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int consume(Parser *parser, TokenType type,
                   const char *message);
static int match(Parser *parser, TokenType type);

static ASTNode *parse_expression(Parser *parser);

static void syntax_error(Parser *parser, const char *message);

static Stmt *parse_function(Parser *parser);

static void advance_token(Parser *parser) {

    /* Stop advancing after an error */
    if (parser->had_error) {
        return;
    }

    parser->current = lexer_next_token(&parser->lexer);

    /* Detect invalid tokens */
    if (parser->current.type == TOKEN_ERROR) {

        fprintf(
            stderr,
            "Lexer Error at line %d: %s\n",
            parser->current.line,
            parser->current.lexeme
        );

        parser->had_error = 1;
    }
}

static int match(Parser *parser, TokenType type) {
    if (parser->current.type != type) {
        return 0;
    }

    advance_token(parser);
    return 1;
}

static ASTNode *parse_expression(Parser *parser);
static ASTNode *parse_term(Parser *parser);
static ASTNode *parse_factor(Parser *parser);
static Stmt *parse_function(Parser *parser);

static ASTNode *parse_factor(Parser *parser) {
    if (parser->had_error) return NULL;

    if (parser->current.type == TOKEN_NUMBER) {
        int value = atoi(parser->current.lexeme);
        advance_token(parser);
        return create_number(value);
    }

    if (parser->current.type == TOKEN_IDENTIFIER) {
        char name[64];

        snprintf(name, sizeof(name), "%s",
                parser->current.lexeme);

        advance_token(parser);

        if (parser->current.type == TOKEN_LPAREN) {
            advance_token(parser);

            ASTNode **arguments = NULL;
            int argument_count = 0;

            if (parser->current.type != TOKEN_RPAREN) {
                do {
                    ASTNode *argument = parse_expression(parser);

                    if (argument == NULL) {
                        for (int i = 0; i < argument_count; i++) {
                            free_ast(arguments[i]);
                        }
                        free(arguments);
                        return NULL;
                    }

                    ASTNode **new_arguments = realloc(
                        arguments,
                        sizeof(ASTNode *) * (argument_count + 1)
                    );

                    if (new_arguments == NULL) {
                        free_ast(argument);

                        for (int i = 0; i < argument_count; i++) {
                            free_ast(arguments[i]);
                        }

                        free(arguments);
                        return NULL;
                    }

                    arguments = new_arguments;
                    arguments[argument_count++] = argument;

                } while (match(parser, TOKEN_COMMA));
            }

            if (!consume(parser, TOKEN_RPAREN,
                        "Expected ')' after function arguments")) {
                for (int i = 0; i < argument_count; i++) {
                    free_ast(arguments[i]);
                }
                free(arguments);
                return NULL;
            }

            return create_call(name, arguments, argument_count);
        }

        return create_variable(name);
    }

    if (match(parser, TOKEN_LPAREN)) {
        ASTNode *node = parse_expression(parser);

        /* Stop if an earlier lexer or parser error occurred */
        if (parser->had_error) {
            free_ast(node);
            return NULL;
        }

        if (!match(parser, TOKEN_RPAREN)) {
            fprintf(stderr,
                    "Syntax error at line %d: expected ')'\n",
                    parser->current.line);

            parser->had_error = 1;
            free_ast(node);
            return NULL;
        }

        return node;
    }

    fprintf(stderr,
            "Syntax error at line %d: expected number, "
            "identifier, or '('\n",
            parser->current.line);

    parser->had_error = 1;
    return NULL;
}


static ASTNode *parse_expression(Parser *parser);

static ASTNode *parse_term(Parser *parser) {
    ASTNode *left = parse_factor(parser);

    while (!parser->had_error &&
           (parser->current.type == TOKEN_STAR ||
            parser->current.type == TOKEN_SLASH ||
            parser->current.type == TOKEN_PERCENT)) {

        TokenType type = parser->current.type;
        advance_token(parser);

        ASTNode *right = parse_factor(parser);

        if (left == NULL || right == NULL) {
            free_ast(left);
            free_ast(right);
            return NULL;
        }

        OperatorType op =
            type == TOKEN_STAR ? OP_MULTIPLY :
            type == TOKEN_SLASH ? OP_DIVIDE : OP_MODULO;

        ASTNode *combined = create_binary(op, left, right);

        if (combined == NULL) {
            free_ast(left);
            free_ast(right);
            parser->had_error = 1;
            return NULL;
        }

        left = combined;
    }

    return left;
}

static ASTNode *parse_addition(Parser *parser) {
    ASTNode *left = parse_term(parser);

    while (!parser->had_error &&
           (parser->current.type == TOKEN_PLUS ||
            parser->current.type == TOKEN_MINUS)) {

        TokenType type = parser->current.type;
        advance_token(parser);

        ASTNode *right = parse_term(parser);

        if (left == NULL || right == NULL) {
            free_ast(left);
            free_ast(right);
            return NULL;
        }

        OperatorType op =
            type == TOKEN_PLUS ? OP_ADD : OP_SUBTRACT;

        ASTNode *combined = create_binary(op, left, right);

        if (combined == NULL) {
            free_ast(left);
            free_ast(right);
            parser->had_error = 1;
            return NULL;
        }

        left = combined;
    }

    return left;
}

static ASTNode *parse_comparison(Parser *parser) {
    ASTNode *left = parse_addition(parser);

    while (!parser->had_error &&
           (parser->current.type == TOKEN_EQUAL ||
            parser->current.type == TOKEN_NOT_EQUAL ||
            parser->current.type == TOKEN_LESS ||
            parser->current.type == TOKEN_LESS_EQUAL ||
            parser->current.type == TOKEN_GREATER ||
            parser->current.type == TOKEN_GREATER_EQUAL)) {

        TokenType type = parser->current.type;
        advance_token(parser);

        ASTNode *right = parse_addition(parser);

        if (left == NULL || right == NULL) {
            free_ast(left);
            free_ast(right);
            return NULL;
        }

        OperatorType op;

        switch (type) {
            case TOKEN_EQUAL: op = OP_EQUAL; break;
            case TOKEN_NOT_EQUAL: op = OP_NOT_EQUAL; break;
            case TOKEN_LESS: op = OP_LESS; break;
            case TOKEN_LESS_EQUAL: op = OP_LESS_EQUAL; break;
            case TOKEN_GREATER: op = OP_GREATER; break;
            default: op = OP_GREATER_EQUAL; break;
        }

        ASTNode *combined = create_binary(op, left, right);

        if (combined == NULL) {
            free_ast(left);
            free_ast(right);
            parser->had_error = 1;
            return NULL;
        }

        left = combined;
    }

    return left;
}

static ASTNode *parse_expression(Parser *parser) {
    return parse_comparison(parser);
}

ASTNode *parser_parse_expression(Parser *parser) {
    return parse_expression(parser);
}


void parser_init(Parser *parser, const char *source) {
    lexer_init(&parser->lexer, source);
    parser->had_error = 0;
    advance_token(parser);
}

// ASTNode *parser_parse_expression(Parser *parser) {
//     return parse_expression(parser);
// }

static void syntax_error(Parser *parser, const char *message) {
    fprintf(stderr, "Syntax error at line %d: %s\n",
            parser->current.line, message);
    parser->had_error = 1;
}

static int consume(Parser *parser, TokenType type,
                   const char *message) {
    if (parser->current.type == type) {
        advance_token(parser);
        return 1;
    }

    syntax_error(parser, message);
    return 0;
}

static Stmt *parse_statement(Parser *parser);

static Stmt *parse_block(Parser *parser) {
    if (!consume(parser, TOKEN_LBRACE, "expected '{'")) {
        return NULL;
    }

    Stmt *first = NULL;

    while (!parser->had_error &&
           parser->current.type != TOKEN_RBRACE &&
           parser->current.type != TOKEN_EOF) {

        Stmt *statement = parse_statement(parser);

        if (statement == NULL) {
            free_stmt(first);
            return NULL;
        }

        append_stmt(&first, statement);
    }

    if (!consume(parser, TOKEN_RBRACE, "expected '}'")) {
        free_stmt(first);
        return NULL;
    }

    return create_block_stmt(first);
}


static Stmt *parse_function(Parser *parser) {
    // Consume the 'func' keyword.
    advance_token(parser);

    if (parser->current.type != TOKEN_IDENTIFIER) {
        syntax_error(parser, "Expected function name");
        return NULL;
    }

    char name[64];

    snprintf(name, sizeof(name), "%s",
             parser->current.lexeme);

    advance_token(parser);

    // Expect '('.
    if (!consume(parser, TOKEN_LPAREN,
                 "Expected '(' after function name")) {
        return NULL;
    }

    char **parameters = NULL;
    int parameter_count = 0;

    // Read parameters.
    if (parser->current.type != TOKEN_RPAREN) {
        do {
            if (parser->current.type != TOKEN_IDENTIFIER) {
                syntax_error(parser, "Expected parameter name");
                goto parameter_error;
            }

            char **new_parameters = realloc(
                parameters,
                sizeof(char *) * (parameter_count + 1)
            );

            if (new_parameters == NULL) {
                goto parameter_error;
            }

            parameters = new_parameters;

            parameters[parameter_count] =
                malloc(strlen(parser->current.lexeme) + 1);

            if (parameters[parameter_count] == NULL) {
                goto parameter_error;
            }

            strcpy(parameters[parameter_count],
                   parser->current.lexeme);

            parameter_count++;

            advance_token(parser);

        } while (match(parser, TOKEN_COMMA));
    }

    if (!consume(parser, TOKEN_RPAREN,
                 "Expected ')' after parameters")) {
        goto parameter_error;
    }

    // Parse function body.
    if (parser->current.type != TOKEN_LBRACE) {
        syntax_error(parser, "Expected '{' before function body");
        goto parameter_error;
    }

    Stmt *body = parse_block(parser);

    if (body == NULL) {
        goto parameter_error;
    }

    return create_function_stmt(
        name,
        parameters,
        parameter_count,
        body
    );

parameter_error:
    for (int i = 0; i < parameter_count; i++) {
        free(parameters[i]);
    }

    free(parameters);
    return NULL;
}

static Stmt *parse_variable_declaration(Parser *parser) {
    advance_token(parser); // consume int

    if (parser->current.type != TOKEN_IDENTIFIER) {
        syntax_error(parser, "expected variable name");
        return NULL;
    }

    char name[64];
    snprintf(name, sizeof(name), "%s", parser->current.lexeme);
    advance_token(parser);

    ASTNode *initializer = NULL;

    if (match(parser, TOKEN_ASSIGN)) {
        initializer = parse_expression(parser);

        if (initializer == NULL) return NULL;
    }

    if (!consume(parser, TOKEN_SEMICOLON,
                 "expected ';' after variable declaration")) {
        free_ast(initializer);
        return NULL;
    }

    return create_var_decl(name, initializer);
}

static Stmt *parse_print(Parser *parser) {
    advance_token(parser); // consume print

    if (!consume(parser, TOKEN_LPAREN, "expected '(' after print")) {
        return NULL;
    }

    ASTNode *expression = parse_expression(parser);

    /* Stop if an earlier lexer or parser error occurred */
    if (parser->had_error) {
        free_ast(expression);
        return NULL;
    }

    if (expression == NULL) {
        return NULL;
    }

    if (!consume(parser, TOKEN_RPAREN, "expected ')' after expression")) {
        free_ast(expression);
        return NULL;
    }

    if (!consume(parser, TOKEN_SEMICOLON, "expected ';' after print")) {
        free_ast(expression);
        return NULL;
    }

    return create_print_stmt(expression);
}

static Stmt *parse_return(Parser *parser) {
    advance_token(parser); // consume return

    ASTNode *expression = parse_expression(parser);

    if (expression == NULL) return NULL;

    if (!consume(parser, TOKEN_SEMICOLON, "expected ';' after return")) {
        free_ast(expression);
        return NULL;
    }

    return create_return_stmt(expression);
}

static Stmt *parse_if(Parser *parser) {
    advance_token(parser); // consume if

    if (!consume(parser, TOKEN_LPAREN, "expected '(' after if")) {
        return NULL;
    }

    ASTNode *condition = parse_expression(parser);

    if (condition == NULL) return NULL;

    if (!consume(parser, TOKEN_RPAREN, "expected ')' after condition")) {
        free_ast(condition);
        return NULL;
    }

    Stmt *then_branch = parse_statement(parser);

    if (then_branch == NULL) {
        free_ast(condition);
        return NULL;
    }

    Stmt *else_branch = NULL;

    if (match(parser, TOKEN_ELSE)) {
        else_branch = parse_statement(parser);

        if (else_branch == NULL) {
            free_ast(condition);
            free_stmt(then_branch);
            return NULL;
        }
    }

    return create_if_stmt(condition, then_branch, else_branch);
}

static Stmt *parse_while(Parser *parser) {
    advance_token(parser); // consume while

    if (!consume(parser, TOKEN_LPAREN, "expected '(' after while")) {
        return NULL;
    }

    ASTNode *condition = parse_expression(parser);

    if (condition == NULL) return NULL;

    if (!consume(parser, TOKEN_RPAREN, "expected ')' after condition")) {
        free_ast(condition);
        return NULL;
    }

    Stmt *body = parse_statement(parser);

    if (body == NULL) {
        free_ast(condition);
        return NULL;
    }

    return create_while_stmt(condition, body);
}

static Stmt *parse_identifier_statement(Parser *parser) {
    // Save the parser state to distinguish assignment from expression.
    Parser saved = *parser;

    char name[64];
    snprintf(name, sizeof(name), "%s", parser->current.lexeme);

    advance_token(parser);

    if (parser->current.type == TOKEN_ASSIGN) {
        advance_token(parser);

        ASTNode *value = parse_expression(parser);
        if (value == NULL) return NULL;

        if (!consume(parser, TOKEN_SEMICOLON,
                     "expected ';' after assignment")) {
            free_ast(value);
            return NULL;
        }

        return create_assignment(name, value);
    }

    // It wasn't an assignment. Restore and parse an expression.
    *parser = saved;

    ASTNode *expression = parse_expression(parser);
    if (expression == NULL) return NULL;

    if (!consume(parser, TOKEN_SEMICOLON,
                 "expected ';' after expression")) {
        free_ast(expression);
        return NULL;
    }

    return create_expression_stmt(expression);
}

static Stmt *parse_statement(Parser *parser) {
    if (parser->had_error) return NULL;
    if (parser->current.type == TOKEN_FUNC) {
        return parse_function(parser);
    }

    switch (parser->current.type) {
        case TOKEN_INT:
            return parse_variable_declaration(parser);

        case TOKEN_PRINT:
            return parse_print(parser);

        case TOKEN_RETURN:
            return parse_return(parser);

        case TOKEN_IF:
            return parse_if(parser);

        case TOKEN_WHILE:
            return parse_while(parser);

        case TOKEN_LBRACE:
            return parse_block(parser);

        case TOKEN_IDENTIFIER:
            return parse_identifier_statement(parser);

        default:
            syntax_error(parser, "unexpected token at start of statement");
            return NULL;
    }
}

Stmt *parser_parse_program(Parser *parser) {
    Stmt *program = NULL;

    while (!parser->had_error &&
           parser->current.type != TOKEN_EOF) {

        Stmt *statement = parse_statement(parser);

        if (statement == NULL) {
            free_stmt(program);
            return NULL;
        }

        append_stmt(&program, statement);
    }

    if (parser->had_error) {
        free_stmt(program);
        return NULL;
    }

    return program;
}