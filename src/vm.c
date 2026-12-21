
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "vm.h"

/* Initialize the virtual machine */

void vm_init(VM *vm) {
    vm->stack_pointer = -1;
    vm->ip = 0;
    vm->frame_pointer = -1;

    /* Initialize operand stack */
    for (int i = 0; i < STACK_SIZE; i++) {
        vm->values[i] = 0;
    }

    /* Initialize activation records */
    for (int i = 0; i < MAX_CALL_DEPTH; i++) {
        vm->frames[i].return_ip = -1;
        vm->frames[i].operand_base = -1;
        vm->frames[i].function_index = -1;

        for (int j = 0; j < FRAME_SIZE; j++) {
            vm->frames[i].locals[j] = 0;
        }
    }
}

/* Push a value onto the stack */
static int push(VM *vm, int value) {

    if (vm->stack_pointer >= STACK_SIZE - 1) {
        printf("VM Error: Stack overflow.\n");
        return 0;
    }

    vm->values[++vm->stack_pointer] = value;

    return 1;
}

/* Remove and return the top stack value */
static int pop(VM *vm, int *value) {

    if (vm->stack_pointer < 0) {
        printf("VM Error: Stack underflow.\n");
        return 0;
    }

    *value = vm->values[vm->stack_pointer--];

    return 1;
}

/* Create a new activation record */
static int create_frame(
    VM *vm,
    Bytecode *bytecode,
    int function_index,
    int return_ip
) {
    if (vm->frame_pointer >= MAX_CALL_DEPTH - 1) {
        printf("VM Error: Maximum function call depth exceeded.\n");
        return 0;
    }

    if (function_index < 0 ||
        function_index >= bytecode->function_count) {
        printf("VM Error: Invalid function index.\n");
        return 0;
    }

    FunctionInfo *function = &bytecode->functions[function_index];

    if (function->entry < 0 ||
    function->entry >= bytecode->count) {

    printf("VM Error: Invalid function entry address.\n");
    return 0;
    }

    if (function->local_count < 0 ||
        function->local_count > FRAME_SIZE ||
        function->parameter_count < 0 ||
        function->parameter_count > function->local_count) {

        printf("VM Error: Invalid function frame size.\n");
        return 0;
    }

    /* Check that all required arguments are available */
    if (vm->stack_pointer + 1 < function->parameter_count) {
        printf("VM Error: Not enough arguments on stack.\n");
        return 0;
    }

    CallFrame *frame = &vm->frames[++vm->frame_pointer];

    frame->return_ip = return_ip;
    frame->operand_base =
        vm->stack_pointer - function->parameter_count;
    frame->function_index = function_index;

    for (int i = 0; i < FRAME_SIZE; i++) {
        frame->locals[i] = 0;
    }

    /* Copy arguments into parameter slots */
    for (int i = function->parameter_count - 1; i >= 0; i--) {
        if (!pop(vm, &frame->locals[i])) {
            vm->frame_pointer--;
            return 0;
        }
    }

    return 1;
}

/* Read a local variable safely */
static int load_local(
    VM *vm,
    Bytecode *bytecode,
    int index,
    int *value
) {
    if (vm->frame_pointer < 0 || index < 0) {
        printf("VM Error: Invalid local variable access.\n");
        return 0;
    }

    int function_index =
        vm->frames[vm->frame_pointer].function_index;

    if (function_index < 0 ||
        function_index >= bytecode->function_count) {
        printf("VM Error: Invalid local variable access.\n");
        return 0;
    }

    int local_count = bytecode->functions[function_index].local_count;

    if (index >= local_count || index >= FRAME_SIZE) {
        printf("VM Error: Invalid local variable access.\n");
        return 0;
    }

    *value = vm->frames[vm->frame_pointer].locals[index];

    return 1;
}

/* Store a value in a local variable */
static int store_local(
    VM *vm,
    Bytecode *bytecode,
    int index,
    int value
) {
    if (vm->frame_pointer < 0 || index < 0) {
        printf("VM Error: Invalid local variable access.\n");
        return 0;
    }

    int function_index =
        vm->frames[vm->frame_pointer].function_index;

    if (function_index < 0 ||
        function_index >= bytecode->function_count) {
        printf("VM Error: Invalid local variable access.\n");
        return 0;
    }

    int local_count = bytecode->functions[function_index].local_count;

    if (index >= local_count || index >= FRAME_SIZE) {
        printf("VM Error: Invalid local variable access.\n");
        return 0;
    }

    vm->frames[vm->frame_pointer].locals[index] = value;

    return 1;
}

/* Return from the current function */
static int return_from_function(VM *vm) {

    if (vm->frame_pointer < 0) {
        printf("VM Error: No active function to return from.\n");
        return 0;
    }

    /* Retrieve return value safely */
    int return_value;

    if (!pop(vm, &return_value)) {
        return 0;
    }

    /* Save caller information */
    CallFrame *frame = &vm->frames[vm->frame_pointer];

    int return_ip = frame->return_ip;
    int operand_base = frame->operand_base;

    /* Remove current activation record */
    vm->frame_pointer--;

    /* Restore caller's operand stack */
    vm->stack_pointer = operand_base;

    /* Restore execution position */
    vm->ip = return_ip;

    /* Push return value for caller */
    if (!push(vm, return_value)) {
        return 0;
    }

    return 1;
}

/* Safely retrieve two operands */
static int pop_two(VM *vm, int *left, int *right) {

    if (!pop(vm, right)) {
        return 0;
    }

    if (!pop(vm, left)) {
        return 0;
    }

    return 1;
}


/* Execute MiniRec bytecode */
void vm_execute(VM *vm, Bytecode *bytecode) {

    /* Validate bytecode array limits */
    if (bytecode->count < 0 ||
        bytecode->count > 1000) {

        printf("VM Error: Invalid bytecode instruction count.\n");
        return;
    }

    if (bytecode->function_count < 0 ||
        bytecode->function_count > 100) {

        printf("VM Error: Invalid function count.\n");
        return;
    }

    int main_index = -1;

    /* Find main function */
    for (int i = 0; i < bytecode->function_count; i++) {
        if (strcmp(bytecode->functions[i].name, "main") == 0) {
            main_index = i;
            break;
        }
    }

    if (main_index == -1) {
        printf("VM Error: main function not found.\n");
        return;
    }

    /* Create main activation record */
    if (!create_frame(vm, bytecode, main_index, -1)) {
        return;
    }

    vm->ip = bytecode->functions[main_index].entry;

    printf("\nStarting MiniRec Virtual Machine...\n");

    while (1) {

        /* Normal termination after main returns */
        if (vm->ip == -1 && vm->frame_pointer == -1) {
            break;
        }

        /* Normal termination at the end of bytecode */
        if (vm->ip == bytecode->count) {
            break;
        }

        /* Reject invalid instruction positions */
        if (vm->ip < 0 || vm->ip > bytecode->count) {
            printf("VM Error: Invalid instruction pointer.\n");
            return;
        }

        Instruction instruction = bytecode->instructions[vm->ip];
        vm->ip++;

        int left, right;

        switch (instruction.op) {

            case BC_PUSH:
                if (!push(vm, instruction.operand)) return;
                break;

            case BC_LOAD: {
                int value;

                if (!load_local(vm, bytecode, instruction.operand, &value)) {
                    return;
                }

                if (!push(vm, value)) {
                    return;
                }

                break;
            }

            case BC_STORE: {
                int value;

                if (!pop(vm, &value)) {
                    return;
                }

                if (!store_local(vm, bytecode, instruction.operand, value)) {
                    return;
                }

                break;
            }

            case BC_ADD:
                if (!pop_two(vm, &left, &right)) return;

                if ((right > 0 && left > INT_MAX - right) ||
                    (right < 0 && left < INT_MIN - right)) {
                    printf("VM Error: Integer overflow in addition.\n");
                    return;
                }

                if (!push(vm, left + right)) return;
                break;

            case BC_SUBTRACT:
                if (!pop_two(vm, &left, &right)) return;

                if ((right < 0 && left > INT_MAX + right) ||
                    (right > 0 && left < INT_MIN + right)) {
                    printf("VM Error: Integer overflow in subtraction.\n");
                    return;
                }

                if (!push(vm, left - right)) return;
                break;
            
            case BC_MULTIPLY:
                if (!pop_two(vm, &left, &right)) return;

                if (left > 0) {
                    if ((right > 0 && left > INT_MAX / right) ||
                        (right < 0 && right < INT_MIN / left)) {
                        printf("VM Error: Integer overflow in multiplication.\n");
                        return;
                    }
                }
                else if (left < 0) {
                    if ((right > 0 && left < INT_MIN / right) ||
                        (right < 0 && left < INT_MAX / right)) {
                        printf("VM Error: Integer overflow in multiplication.\n");
                        return;
                    }
                }

                if (!push(vm, left * right)) return;
                break;
    
            case BC_DIVIDE:
                if (!pop_two(vm, &left, &right)) return;

                if (right == 0) {
                    printf("VM Error: Division by zero.\n");
                    return;
                }

                if (left == INT_MIN && right == -1) {
                    printf("VM Error: Integer overflow in division.\n");
                    return;
                }

                if (!push(vm, left / right)) return;
                break;

            case BC_MODULO:
                if (!pop_two(vm, &left, &right)) return;

                if (right == 0) {
                    printf("VM Error: Modulo by zero.\n");
                    return;
                }

                if (left == INT_MIN && right == -1) {
                    printf("VM Error: Integer overflow in modulo.\n");
                    return;
                }

                if (!push(vm, left % right)) return;
                break;

            case BC_EQUAL:
                if (!pop_two(vm, &left, &right)) return;
                if (!push(vm, left == right)) return;
                break;

            case BC_NOT_EQUAL:
                if (!pop_two(vm, &left, &right)) return;
                if (!push(vm, left != right)) return;
                break;

            case BC_LESS:
                if (!pop_two(vm, &left, &right)) return;
                if (!push(vm, left < right)) return;
                break;

            case BC_LESS_EQUAL:
                if (!pop_two(vm, &left, &right)) return;
                if (!push(vm, left <= right)) return;
                break;

            case BC_GREATER:
                if (!pop_two(vm, &left, &right)) return;
                if (!push(vm, left > right)) return;
                break;

            case BC_GREATER_EQUAL:
                if (!pop_two(vm, &left, &right)) return;
                if (!push(vm, left >= right)) return;
                break;

            case BC_PRINT: {
                int value;
                if (!pop(vm, &value)) return;
                printf("%d\n", value);
                break;
            }
            
            case BC_POP: {
                int unused_value;

                if (!pop(vm, &unused_value)) {
                    return;
                }

                break;
            }

            case BC_JUMP:
                if (instruction.operand < 0 ||
                    instruction.operand > bytecode->count) {
                    printf("VM Error: Invalid jump target.\n");
                    return;
                }

                vm->ip = instruction.operand;
                break;

            case BC_JUMP_IF_FALSE: {
                int condition;

                if (!pop(vm, &condition)) {
                    return;
                }

                if (instruction.operand < 0 ||
                    instruction.operand > bytecode->count) {
                    printf("VM Error: Invalid jump target.\n");
                    return;
                }

                if (condition == 0) {
                    vm->ip = instruction.operand;
                }

                break;
            }

            case BC_CALL: {
                if (!create_frame(
                    vm,
                    bytecode,
                    instruction.operand,
                    vm->ip
                )) {
                    return;
                }

                vm->ip =
                    bytecode->functions[instruction.operand].entry;
                break;
            }

            case BC_RETURN:
                if (!return_from_function(vm)) return;
                break;

            default:
                printf("VM Error: Unknown bytecode instruction.\n");
                return;
        }
    }

    printf("MiniRec Virtual Machine execution finished.\n");
}