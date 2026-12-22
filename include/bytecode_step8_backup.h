
#ifndef BYTECODE_H
#define BYTECODE_H

#include "ast.h"

typedef enum {
    BC_PUSH,
    BC_ADD,
    BC_SUBTRACT,
    BC_MULTIPLY,
    BC_DIVIDE,
    BC_MODULO,
    BC_STORE,
    BC_LOAD,
    BC_PRINT,
    BC_RETURN
} BytecodeOp;

typedef struct {
    BytecodeOp op;
    int operand;
} Instruction;

typedef struct {
    char name[64];
    int index;
} Variable;

typedef struct {
    Instruction instructions[1000];
    int count;

    Variable variables[100];
    int variable_count;
} Bytecode;

void bytecode_init(Bytecode *bytecode);

void emit_instruction(
    Bytecode *bytecode,
    BytecodeOp op,
    int operand
);

void print_bytecode(Bytecode *bytecode);

void generate_expression_bytecode(
    ASTNode *node,
    Bytecode *bytecode
);

void generate_statement_bytecode(
    Stmt *statement,
    Bytecode *bytecode
);

#endif