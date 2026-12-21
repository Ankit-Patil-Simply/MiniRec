
#ifndef BYTECODE_H
#define BYTECODE_H

#include "ast.h"

typedef enum {
    BC_PUSH,

    /* Arithmetic */
    BC_ADD,
    BC_SUBTRACT,
    BC_MULTIPLY,
    BC_DIVIDE,
    BC_MODULO,

    /* Comparisons */
    BC_EQUAL,
    BC_NOT_EQUAL,
    BC_LESS,
    BC_LESS_EQUAL,
    BC_GREATER,
    BC_GREATER_EQUAL,

    /* Variables */
    BC_STORE,
    BC_LOAD,

    /* Output and control flow */
    BC_PRINT,
    BC_POP,
    BC_JUMP,
    BC_JUMP_IF_FALSE,

    /* Functions */
    BC_CALL,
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

/* Information about each function */
typedef struct {
    char name[64];
    int entry;
    int parameter_count;
    int local_count;
} FunctionInfo;

typedef struct {
    Instruction instructions[1000];
    int count;

    /* Indicates whether bytecode generation failed */
    int had_error;

    Variable variables[100];
    int variable_count;

    FunctionInfo functions[100];
    int function_count;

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