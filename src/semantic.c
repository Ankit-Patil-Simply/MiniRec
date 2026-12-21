
#include "semantic.h"
#include <stdio.h>
#include <string.h>

/* Initialize the symbol table */
void semantic_init(SymbolTable *table) {
    table->function_count = 0;
    table->variable_count = 0;
    table->had_error = 0;
}

/* Find a function by name */
static FunctionSymbol *find_function(
    SymbolTable *table,
    const char *name
) {
    for (int i = 0; i < table->function_count; i++) {
        if (strcmp(table->functions[i].name, name) == 0) {
            return &table->functions[i];
        }
    }

    return NULL;
}

/* Find a variable in the current function scope */
static VariableSymbol *find_variable(
    SymbolTable *table,
    const char *name,
    int scope_id
) {
    for (int i = 0; i < table->variable_count; i++) {
        if (
            strcmp(table->variables[i].name, name) == 0 &&
            table->variables[i].scope_id == scope_id
        ) {
            return &table->variables[i];
        }
    }

    return NULL;
}

/* Register a variable in the symbol table */
static void register_variable(
    SymbolTable *table,
    const char *name,
    int scope_id,
    int is_parameter
) {
    /* Check for duplicate variable in the same scope */
    if (find_variable(table, name, scope_id) != NULL) {
        printf(
            "Semantic Error: Duplicate variable '%s'\n",
            name
        );

        table->had_error = 1;
        return;
    }

    if (table->variable_count >= 500) {
        printf("Semantic Error: Too many variables\n");
        table->had_error = 1;
        return;
    }

    VariableSymbol *symbol =
        &table->variables[table->variable_count];

    snprintf(symbol->name, sizeof(symbol->name), "%s", name);

    symbol->scope_id = scope_id;
    symbol->is_parameter = is_parameter;

    table->variable_count++;
}

/* Register all functions */
static void register_functions(
    Stmt *program,
    SymbolTable *table
) {
    for (Stmt *stmt = program; stmt != NULL; stmt = stmt->next) {

        if (stmt->type != STMT_FUNCTION) {
            continue;
        }

        char *name = stmt->data.function.name;

        if (find_function(table, name) != NULL) {
            printf("Semantic Error: Duplicate function '%s'\n", name);
            table->had_error = 1;
            continue;
        }

        if (table->function_count >= 100) {
            printf("Semantic Error: Too many functions\n");
            table->had_error = 1;
            return;
        }

        FunctionSymbol *symbol =
            &table->functions[table->function_count];

        snprintf(symbol->name, sizeof(symbol->name), "%s", name);

        symbol->parameter_count =
            stmt->data.function.parameter_count;

        table->function_count++;
    }
}

/* Check expressions and function calls */
static void check_expression(
    ASTNode *node,
    SymbolTable *table,
    int scope_id
) {
    if (node == NULL) {
        return;
    }

    switch (node->type) {

        case AST_NUMBER:
            break;

        case AST_VARIABLE:
            if (find_variable(
                    table,
                    node->data.variable,
                    scope_id
                ) == NULL) {

                printf(
                    "Semantic Error: Undefined variable '%s'\n",
                    node->data.variable
                );

                table->had_error = 1;
            }
            break;

        case AST_BINARY:
            check_expression(node->data.binary.left, table, scope_id);
            check_expression(node->data.binary.right, table, scope_id);
            break;

        case AST_CALL: {
            FunctionSymbol *function =
                find_function(table, node->data.call.name);

            if (function == NULL) {
                printf(
                    "Semantic Error: Undefined function '%s'\n",
                    node->data.call.name
                );
                table->had_error = 1;
            } else if (
                function->parameter_count !=
                node->data.call.argument_count
            ) {
                printf(
                    "Semantic Error: Function '%s' expects %d arguments, but received %d\n",
                    node->data.call.name,
                    function->parameter_count,
                    node->data.call.argument_count
                );
                table->had_error = 1;
            }

            for (int i = 0;
                 i < node->data.call.argument_count;
                 i++) {
                check_expression(
                    node->data.call.arguments[i],
                    table,
                    scope_id
                );
            }

            break;
        }
    }
}

/* Register variables and traverse statements */
static void check_statement(
    Stmt *stmt,
    SymbolTable *table,
    int scope_id,
    int *next_scope_id
) {
    for (; stmt != NULL; stmt = stmt->next) {

        switch (stmt->type) {

            case STMT_VAR_DECL:
                check_expression(
                    stmt->data.var_decl.initializer,
                    table,
                    scope_id
                );

                register_variable(
                    table,
                    stmt->data.var_decl.name,
                    scope_id,
                    0
                );
                break;
            
            case STMT_ASSIGN:

                /* Check whether the assigned variable exists */
                if (find_variable(
                        table,
                        stmt->data.assign.name,
                        scope_id
                    ) == NULL) {

                    printf(
                        "Semantic Error: Undefined variable '%s'\n",
                        stmt->data.assign.name
                    );

                    table->had_error = 1;
                }

                /* Check the assigned expression */
                check_expression(
                    stmt->data.assign.value,
                    table,
                    scope_id
                );

                break;

            case STMT_PRINT:
                check_expression(
                    stmt->data.print_expr,
                    table,
                    scope_id
                );
                break;

            case STMT_RETURN:
                check_expression(
                    stmt->data.return_expr,
                    table,
                    scope_id
                );
                break;

            case STMT_IF:
                check_expression(
                    stmt->data.if_stmt.condition,
                    table,
                    scope_id
                );

                check_statement(
                    stmt->data.if_stmt.then_branch,
                    table,
                    scope_id,
                    next_scope_id
                );

                check_statement(
                    stmt->data.if_stmt.else_branch,
                    table,
                    scope_id,
                    next_scope_id
                );
                break;

            case STMT_WHILE:
                check_expression(
                    stmt->data.while_stmt.condition,
                    table,
                    scope_id
                );

                check_statement(
                    stmt->data.while_stmt.body,
                    table,
                    scope_id,
                    next_scope_id
                );
                break;

            case STMT_BLOCK:
                check_statement(
                    stmt->data.block.first,
                    table,
                    scope_id,
                    next_scope_id
                );
                break;

            case STMT_EXPRESSION:
                check_expression(
                    stmt->data.expression,
                    table,
                    scope_id
                );
                break;

            case STMT_FUNCTION: {
                int function_scope = (*next_scope_id)++;

                /* Register function parameters */
                for (int i = 0;
                     i < stmt->data.function.parameter_count;
                     i++) {

                    register_variable(
                        table,
                        stmt->data.function.parameters[i],
                        function_scope,
                        1
                    );
                }

                /* Register local variables */
                check_statement(
                    stmt->data.function.body,
                    table,
                    function_scope,
                    next_scope_id
                );

                break;
            }
        }
    }
}

/* Main semantic analysis function */
void semantic_analyze(
    Stmt *program,
    SymbolTable *table
) {
    semantic_init(table);

    register_functions(program, table);

    int next_scope_id = 1;

    check_statement(
        program,
        table,
        0,
        &next_scope_id
    );
}
