
#include "ast.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ASTNode *create_number(int value) {
    ASTNode *node = malloc(sizeof(ASTNode));

    if (node == NULL) return NULL;

    node->type = AST_NUMBER;
    node->data.number = value;

    return node;
}

ASTNode *create_variable(const char *name) {
    ASTNode *node = malloc(sizeof(ASTNode));

    if (node == NULL) return NULL;

    node->type = AST_VARIABLE;

    strncpy(node->data.variable, name, 63);
    node->data.variable[63] = '\0';

    return node;
}

ASTNode *create_binary(
    OperatorType op,
    ASTNode *left,
    ASTNode *right
) {
    ASTNode *node = malloc(sizeof(ASTNode));

    if (node == NULL) return NULL;

    node->type = AST_BINARY;
    node->data.binary.op = op;
    node->data.binary.left = left;
    node->data.binary.right = right;

    return node;
}

ASTNode *create_call(char *name, ASTNode **arguments, int argument_count) {
    ASTNode *node = calloc(1, sizeof(ASTNode));

    if (node == NULL) {
        return NULL;
    }

    node->type = AST_CALL;

    snprintf(node->data.call.name, sizeof(node->data.call.name), "%s", name);

    node->data.call.arguments = arguments;
    node->data.call.argument_count = argument_count;

    return node;
}

Stmt *create_function_stmt(
    char *name,
    char **parameters,
    int parameter_count,
    Stmt *body
) {
    Stmt *stmt = calloc(1, sizeof(Stmt));

    if (stmt == NULL) {
        return NULL;
    }

    stmt->type = STMT_FUNCTION;

    snprintf(stmt->data.function.name,
             sizeof(stmt->data.function.name),
             "%s", name);

    stmt->data.function.parameters = parameters;
    stmt->data.function.parameter_count = parameter_count;
    stmt->data.function.body = body;

    return stmt;
}


void free_ast(ASTNode *node) {
    if (node == NULL) return;

    if (node->type == AST_BINARY) {
        free_ast(node->data.binary.left);
        free_ast(node->data.binary.right);
    }

    else if (node->type == AST_CALL) {
        for (int i = 0; i < node->data.call.argument_count; i++) {
            free_ast(node->data.call.arguments[i]);
        }

        free(node->data.call.arguments);
    }

    free(node);
}

void print_ast(ASTNode *node, int indent) {
    if (node == NULL) return;

    for (int i = 0; i < indent; i++) {
        printf("  ");
    }

    if (node->type == AST_NUMBER) {
        printf("NUMBER: %d\n", node->data.number);
    }
    else if (node->type == AST_VARIABLE) {
        printf("VARIABLE: %s\n", node->data.variable);
    }
    else if (node->type == AST_CALL) {
        printf("FUNCTION CALL: %s\n", node->data.call.name);

        for (int i = 0; i < node->data.call.argument_count; i++) {
            print_ast(node->data.call.arguments[i], indent + 1);
        }
    }
    else if (node->type == AST_BINARY) {
        const char *operator_name = "?";

        switch (node->data.binary.op) {
            case OP_ADD: operator_name = "ADD"; break;
            case OP_SUBTRACT: operator_name = "SUBTRACT"; break;
            case OP_MULTIPLY: operator_name = "MULTIPLY"; break;
            case OP_DIVIDE: operator_name = "DIVIDE"; break;
            case OP_MODULO: operator_name = "MODULO"; break;
            case OP_EQUAL: operator_name = "EQUAL"; break;
            case OP_NOT_EQUAL: operator_name = "NOT_EQUAL"; break;
            case OP_LESS: operator_name = "LESS"; break;
            case OP_LESS_EQUAL: operator_name = "LESS_EQUAL"; break;
            case OP_GREATER: operator_name = "GREATER"; break;
            case OP_GREATER_EQUAL: operator_name = "GREATER_EQUAL"; break;
        }

        printf("%s\n", operator_name);

        print_ast(node->data.binary.left, indent + 1);
        print_ast(node->data.binary.right, indent + 1);
    }
}

static Stmt *new_stmt(StmtType type) {
    Stmt *statement = calloc(1, sizeof(Stmt));

    if (statement == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    statement->type = type;
    statement->next = NULL;

    return statement;
}

Stmt *create_var_decl(const char *name, ASTNode *initializer) {
    Stmt *s = new_stmt(STMT_VAR_DECL);
    if (s == NULL) {
        free_ast(initializer);
        return NULL;
    }

    snprintf(s->data.var_decl.name, 64, "%s", name);
    s->data.var_decl.initializer = initializer;
    return s;
}

Stmt *create_assignment(const char *name, ASTNode *value) {
    Stmt *s = new_stmt(STMT_ASSIGN);
    if (s == NULL) {
        free_ast(value);
        return NULL;
    }

    snprintf(s->data.assign.name, 64, "%s", name);
    s->data.assign.value = value;
    return s;
}

Stmt *create_print_stmt(ASTNode *expression) {
    Stmt *s = new_stmt(STMT_PRINT);
    if (s == NULL) {
        free_ast(expression);
        return NULL;
    }

    s->data.print_expr = expression;
    return s;
}

Stmt *create_return_stmt(ASTNode *expression) {
    Stmt *s = new_stmt(STMT_RETURN);
    if (s == NULL) {
        free_ast(expression);
        return NULL;
    }

    s->data.return_expr = expression;
    return s;
}

Stmt *create_if_stmt(ASTNode *condition, Stmt *then_branch,
                     Stmt *else_branch) {
    Stmt *s = new_stmt(STMT_IF);
    if (s == NULL) {
        free_ast(condition);
        free_stmt(then_branch);
        free_stmt(else_branch);
        return NULL;
    }

    s->data.if_stmt.condition = condition;
    s->data.if_stmt.then_branch = then_branch;
    s->data.if_stmt.else_branch = else_branch;
    return s;
}

Stmt *create_while_stmt(ASTNode *condition, Stmt *body) {
    Stmt *s = new_stmt(STMT_WHILE);
    if (s == NULL) {
        free_ast(condition);
        free_stmt(body);
        return NULL;
    }

    s->data.while_stmt.condition = condition;
    s->data.while_stmt.body = body;
    return s;
}

Stmt *create_block_stmt(Stmt *first) {
    Stmt *s = new_stmt(STMT_BLOCK);
    if (s == NULL) {
        free_stmt(first);
        return NULL;
    }

    s->data.block.first = first;
    return s;
}

Stmt *create_expression_stmt(ASTNode *expression) {
    Stmt *s = new_stmt(STMT_EXPRESSION);
    if (s == NULL) {
        free_ast(expression);
        return NULL;
    }

    s->data.expression = expression;
    return s;
}

void append_stmt(Stmt **first, Stmt *statement) {
    if (statement == NULL) return;

    if (*first == NULL) {
        *first = statement;
        return;
    }

    Stmt *current = *first;

    while (current->next != NULL) {
        current = current->next;
    }

    current->next = statement;
}

void free_stmt(Stmt *statement) {
    while (statement != NULL) {
        Stmt *next = statement->next;

        switch (statement->type) {
            case STMT_VAR_DECL:
                free_ast(statement->data.var_decl.initializer);
                break;

            case STMT_ASSIGN:
                free_ast(statement->data.assign.value);
                break;

            case STMT_PRINT:
                free_ast(statement->data.print_expr);
                break;

            case STMT_RETURN:
                free_ast(statement->data.return_expr);
                break;

            case STMT_IF:
                free_ast(statement->data.if_stmt.condition);
                free_stmt(statement->data.if_stmt.then_branch);
                free_stmt(statement->data.if_stmt.else_branch);
                break;

            case STMT_WHILE:
                free_ast(statement->data.while_stmt.condition);
                free_stmt(statement->data.while_stmt.body);
                break;

            case STMT_BLOCK:
                free_stmt(statement->data.block.first);
                break;

            case STMT_EXPRESSION:
                free_ast(statement->data.expression);
                break;

            case STMT_FUNCTION:
                for (int i = 0;
                     i < statement->data.function.parameter_count;
                     i++) {
                    free(statement->data.function.parameters[i]);
                }

                free(statement->data.function.parameters);
                free_stmt(statement->data.function.body);
                break;
        }

        free(statement);
        statement = next;
    }
}


void print_stmt(Stmt *statement, int indent) {
    while (statement != NULL) {
        for (int i = 0; i < indent; i++) {
            printf("  ");
        }

        switch (statement->type) {
            case STMT_VAR_DECL:
                printf("VARIABLE DECLARATION: %s\n",
                       statement->data.var_decl.name);
                print_ast(statement->data.var_decl.initializer,
                          indent + 1);
                break;

            case STMT_ASSIGN:
                printf("ASSIGNMENT: %s\n",
                       statement->data.assign.name);
                print_ast(statement->data.assign.value,
                          indent + 1);
                break;

            case STMT_PRINT:
                printf("PRINT\n");
                print_ast(statement->data.print_expr, indent + 1);
                break;

            case STMT_RETURN:
                printf("RETURN\n");
                print_ast(statement->data.return_expr, indent + 1);
                break;

            case STMT_IF:
                printf("IF\n");
                print_ast(statement->data.if_stmt.condition,
                          indent + 1);
                print_stmt(statement->data.if_stmt.then_branch,
                           indent + 1);

                if (statement->data.if_stmt.else_branch != NULL) {
                    for (int i = 0; i < indent; i++) {
                        printf("  ");
                    }
                    printf("ELSE\n");

                    print_stmt(statement->data.if_stmt.else_branch,
                               indent + 1);
                }
                break;

            case STMT_WHILE:
                printf("WHILE\n");
                print_ast(statement->data.while_stmt.condition,
                          indent + 1);
                print_stmt(statement->data.while_stmt.body,
                           indent + 1);
                break;

            case STMT_BLOCK:
                printf("BLOCK\n");
                print_stmt(statement->data.block.first,
                           indent + 1);
                break;

            case STMT_EXPRESSION:
                printf("EXPRESSION STATEMENT\n");
                print_ast(statement->data.expression, indent + 1);
                break;

            case STMT_FUNCTION:
                printf("FUNCTION: %s\n",
                       statement->data.function.name);

                for (int i = 0;
                     i < statement->data.function.parameter_count;
                     i++) {
                    for (int j = 0; j < indent + 1; j++) {
                        printf("  ");
                    }

                    printf("PARAMETER: %s\n",
                           statement->data.function.parameters[i]);
                }

                print_stmt(statement->data.function.body,
                           indent + 1);
                break;
        }

        statement = statement->next;
    }
}