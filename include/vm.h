#ifndef VM_H
#define VM_H

#include "bytecode.h"

#define STACK_SIZE 1000
#define FRAME_SIZE 100
#define MAX_CALL_DEPTH 256

/* Information maintained for each active function call */
typedef struct {
    int return_ip;
    int operand_base;
    int function_index;

    int locals[FRAME_SIZE];
} CallFrame;

/* Virtual Machine */
typedef struct {
    int values[STACK_SIZE];
    int stack_pointer;
    int ip;

    CallFrame frames[MAX_CALL_DEPTH];
    int frame_pointer;
} VM;

void vm_init(VM *vm);
void vm_execute(VM *vm, Bytecode *bytecode);

#endif