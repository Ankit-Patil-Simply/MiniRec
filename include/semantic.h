
#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"

/* Function information */
typedef struct {
    char name[64];
    int parameter_count;
} FunctionSymbol;

/* Variable information */
typedef struct {
    char name[64];
    int scope_id;
    int is_parameter;
} VariableSymbol;

/* Complete semantic symbol table */
typedef struct {
    FunctionSymbol functions[100];
    int function_count;

    VariableSymbol variables[500];
    int variable_count;

    int had_error;
} SymbolTable;

void semantic_init(SymbolTable *table);

void semantic_analyze(Stmt *program, SymbolTable *table);

#endif