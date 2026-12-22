# MiniRec – A Mini Programming Language Compiler in C

## 1. Project Overview

**MiniRec** is a custom compiler developed in C for a small programming language that supports functions, parameters, local variables, recursion, conditional statements, loops, arithmetic expressions, and comparisons.

The project demonstrates the major stages of compiler construction, from lexical analysis to program execution through a custom stack-based Virtual Machine (VM).

The compiler follows this pipeline:

```text
Source Code
    |
    v
Lexical Analysis (Lexer)
    |
    v
Syntax Analysis (Parser)
    |
    v
Abstract Syntax Tree (AST)
    |
    v
Semantic Analysis
    |
    v
Bytecode Generation
    |
    v
Virtual Machine (VM)
    |
    v
Program Output
```

## 2. Features

- Custom programming language with C-like syntax.
- Lexical analysis and token generation.
- Recursive-descent parser.
- Abstract Syntax Tree (AST) construction.
- Semantic analysis and variable scope management.
- Function declarations and function calls.
- Parameter passing and local variables.
- Recursive function execution.
- Conditional statements (`if` and `else`).
- Looping using `while`.
- Arithmetic and comparison operations.
- Bytecode generation.
- Custom stack-based Virtual Machine.
- Runtime and compile-time error handling.
- Automated testing of compiler functionality.

## 3. MiniRec Language Reference

This section documents the keywords, operators, and syntax currently implemented in MiniRec.

### 3.1 Reserved Keywords

MiniRec currently recognizes seven reserved keywords:

| Keyword | Purpose |
|---|---|
| `func` | Declares a function |
| `int` | Declares an integer variable |
| `if` | Starts a conditional statement |
| `else` | Defines an alternative conditional branch |
| `while` | Starts a loop |
| `return` | Returns a value from a function |
| `print` | Displays an expression's value |

**Important:** Keywords are case-sensitive. For example, `func` is recognized, while `Func` is treated as an identifier.

### 3.2 Identifiers

Identifiers represent function names, variable names, and parameter names.

Rules implemented by the lexer:

- Must begin with an alphabetic character or underscore (`_`).
- Remaining characters may contain letters, digits, or underscores.
- Identifiers are case-sensitive.
- Reserved keywords cannot be used as ordinary identifiers.

Examples:

```c
x
total
number1
calculate_sum
_temp
```

### 3.3 Data Types and Literals

The current language supports:

- Integer variable declarations using `int`.
- Integer numeric literals consisting of decimal digits.

Example:

```c
int age = 25;
int total = 100;
int result;
```

Variables can be declared with or without an initial value.

Floating-point values, strings, characters, arrays, and user-defined data types are not currently implemented in the lexer/parser shown here.

### 3.4 Arithmetic Operators

| Operator | Operation | Example |
|---|---|---|
| `+` | Addition | `a + b` |
| `-` | Subtraction | `a - b` |
| `*` | Multiplication | `a * b` |
| `/` | Division | `a / b` |
| `%` | Modulus | `a % b` |

Example:

```c
func main() {
    int a = 20;
    int b = 6;

    print(a + b);
    print(a - b);
    print(a * b);
    print(a / b);
    print(a % b);
}
```

### 3.5 Comparison Operators

| Operator | Meaning | Example |
|---|---|---|
| `==` | Equal to | `a == b` |
| `!=` | Not equal to | `a != b` |
| `<` | Less than | `a < b` |
| `<=` | Less than or equal to | `a <= b` |
| `>` | Greater than | `a > b` |
| `>=` | Greater than or equal to | `a >= b` |

These operators can be used in conditional expressions.

Example:

```c
if (a >= b) {
    print(a);
}
```

### 3.6 Assignment Operator

The `=` operator assigns a value to a variable.

```c
int x = 10;
x = 20;
```

Assignment is supported as a statement, not as an expression inside another expression.

### 3.7 Other Recognized Symbols

| Symbol | Purpose |
|---|---|
| `(` `)` | Parentheses |
| `{` `}` | Blocks and function bodies |
| `;` | Statement terminator |
| `,` | Separates function parameters and arguments |

The lexer also recognizes the standalone `!` symbol as a token. However, the current parser does not implement it as a logical NOT expression operator.

## 4. Expression Syntax and Operator Precedence

MiniRec uses a recursive-descent expression parser.

The implemented precedence, from highest to lowest, is:

| Precedence | Operators | Associativity |
|---|---|---|
| 1 | `*`, `/`, `%` | Left-to-right |
| 2 | `+`, `-` | Left-to-right |
| 3 | `==`, `!=`, `<`, `<=`, `>`, `>=` | Left-to-right |

Parentheses can be used to group expressions.

Examples:

```c
print(10 + 5 * 2);
print((10 + 5) * 2);
print(20 / 5 + 3);
print(10 > 5);
```

The parser currently supports numeric literals, variable references, function calls, parenthesized expressions, arithmetic expressions, and comparison expressions.

**Current limitations:** Unary operators such as `-x`, logical operators such as `&&` and `||`, and standalone logical negation are not implemented by the current expression parser. A negative value can be expressed through subtraction, for example `0 - 5`.

## 5. Language Syntax

### 5.1 Function Declaration

Functions are declared using the `func` keyword.

Syntax:

```c
func function_name(parameter1, parameter2) {
    // statements
}
```

Example:

```c
func add(a, b) {
    return a + b;
}
```

Functions can accept zero or more parameters.

### 5.2 Function Call

Functions can be called with arguments.

Syntax:

```c
function_name(argument1, argument2);
```

Example:

```c
func add(a, b) {
    return a + b;
}

func main() {
    int result = add(10, 20);
    print(result);
}
```

Function calls can also be used inside expressions:

```c
print(add(5, 10));
```

### 5.3 Variable Declaration

Syntax:

```c
int variable_name;
int variable_name = expression;
```

Examples:

```c
int age = 22;
int marks;
int result = age + 10;
```

### 5.4 Variable Assignment

Syntax:

```c
variable_name = expression;
```

Example:

```c
int x = 10;
x = x + 5;
```

### 5.5 Print Statement

Syntax:

```c
print(expression);
```

Example:

```c
print(100);
print(10 + 20);

int x = 50;
print(x);
```

### 5.6 Return Statement

Syntax:

```c
return expression;
```

Example:

```c
func square(n) {
    return n * n;
}
```

The current parser requires a return expression followed by a semicolon.

### 5.7 If Statement

Syntax:

```c
if (condition) {
    // statements
}
```

Example:

```c
func main() {
    int x = 10;

    if (x > 5) {
        print(x);
    }
}
```

### 5.8 If-Else Statement

Syntax:

```c
if (condition) {
    // statements
} else {
    // statements
}
```

Example:

```c
func main() {
    int x = 5;

    if (x > 10) {
        print(1);
    } else {
        print(0);
    }
}
```

### 5.9 While Loop

Syntax:

```c
while (condition) {
    // statements
}
```

Example:

```c
func main() {
    int i = 1;

    while (i <= 5) {
        print(i);
        i = i + 1;
    }
}
```

### 5.10 Nested Blocks

Blocks are enclosed in curly braces.

Example:

```c
func main() {
    int x = 10;

    if (x > 5) {
        while (x > 0) {
            print(x);
            x = x - 1;
        }
    }
}
```

## 6. Complete MiniRec Program Examples

### Example 1: Basic Arithmetic

```c
func main() {
    int a = 10;
    int b = 20;

    int sum = a + b;

    print(sum);
}
```

Expected output:

```text
30
```

### Example 2: Factorial Using Recursion

```c
func factorial(n) {
    if (n <= 1) {
        return 1;
    }

    return n * factorial(n - 1);
}

func main() {
    print(factorial(5));
}
```

Expected output:

```text
120
```

### Example 3: Fibonacci Using Recursion

```c
func fibonacci(n) {
    if (n <= 1) {
        return n;
    }

    return fibonacci(n - 1) + fibonacci(n - 2);
}

func main() {
    print(fibonacci(6));
}
```

Expected output:

```text
8
```

### Example 4: Loop and Conditional Statement

```c
func main() {
    int i = 1;

    while (i <= 5) {
        if (i % 2 == 0) {
            print(i);
        }

        i = i + 1;
    }
}
```

Expected output:

```text
2
4
```

## 7. Simplified Grammar Reference

The following grammar summarizes the syntax implemented by the parser. It is a simplified representation of the current recursive-descent implementation.

```text
program
    -> statement*

statement
    -> function
     | variable_declaration
     | print_statement
     | return_statement
     | if_statement
     | while_statement
     | block
     | identifier_statement

function
    -> "func" IDENTIFIER
       "(" parameters? ")" block

parameters
    -> IDENTIFIER ("," IDENTIFIER)*

variable_declaration
    -> "int" IDENTIFIER ("=" expression)? ";"

print_statement
    -> "print" "(" expression ")" ";"

return_statement
    -> "return" expression ";"

if_statement
    -> "if" "(" expression ")" statement
       ("else" statement)?

while_statement
    -> "while" "(" expression ")" statement

block
    -> "{" statement* "}"

identifier_statement
    -> IDENTIFIER "=" expression ";"
     | expression ";"

expression
    -> comparison

comparison
    -> addition (comparison_operator addition)*

addition
    -> term (("+" | "-") term)*

term
    -> factor (("*" | "/" | "%") factor)*

factor
    -> NUMBER
     | IDENTIFIER
     | function_call
     | "(" expression ")"

function_call
    -> IDENTIFIER "(" arguments? ")"

arguments
    -> expression ("," expression)*
```

Note: The parser accepts function declarations wherever it accepts statements. The grammar above describes syntax, not semantic validity. For example, semantic analysis may still reject undefined variables or invalid function calls.

## 8. Compiler Architecture

### 8.1 Lexical Analysis

Files: `src/lexer.c`, `include/common.h`

Responsibilities:

- Reads the source program character by character.
- Identifies keywords, identifiers, numbers, and operators.
- Generates tokens for the parser.
- Tracks source line numbers.
- Detects invalid characters.

### 8.2 Syntax Analysis

Files: `src/parser.c`, `include/parser.h`

Responsibilities:

- Implements recursive-descent parsing.
- Checks whether tokens follow the language grammar.
- Constructs AST nodes.
- Handles functions, expressions, declarations, loops, and conditions.
- Reports syntax errors.

### 8.3 Abstract Syntax Tree

Files: `src/ast.c`, `include/ast.h`

Responsibilities:

- Represents the program using structured nodes.
- Stores expressions, function calls, and statements.
- Provides structures used by later compiler stages.

### 8.4 Semantic Analysis

Files: `src/semantic.c`, `include/semantic.h`

Responsibilities:

- Checks variable declarations and usage.
- Checks function definitions and calls.
- Validates function argument counts.
- Manages variable scopes.
- Detects semantic errors.

### 8.5 Bytecode Generation

Files: `src/bytecode.c`, `include/bytecode.h`

Responsibilities:

- Converts the AST into bytecode instructions.
- Generates instructions for arithmetic and comparisons.
- Handles variable loading and storing.
- Generates control-flow instructions.
- Handles function calls and returns.

### 8.6 Virtual Machine

Files: `src/vm.c`, `include/vm.h`

Responsibilities:

- Executes generated bytecode.
- Uses a stack-based execution model.
- Manages function calls and activation records.
- Supports recursive execution.
- Handles runtime errors and resource limits.

## 9. Bytecode Instructions

The current bytecode instruction set includes:

| Instruction | Purpose |
|---|---|
| `BC_PUSH` | Pushes a constant onto the stack |
| `BC_ADD` | Addition |
| `BC_SUBTRACT` | Subtraction |
| `BC_MULTIPLY` | Multiplication |
| `BC_DIVIDE` | Division |
| `BC_MODULO` | Modulus |
| `BC_EQUAL` | Equality comparison |
| `BC_NOT_EQUAL` | Inequality comparison |
| `BC_LESS` | Less-than comparison |
| `BC_LESS_EQUAL` | Less-than-or-equal comparison |
| `BC_GREATER` | Greater-than comparison |
| `BC_GREATER_EQUAL` | Greater-than-or-equal comparison |
| `BC_STORE` | Stores a variable value |
| `BC_LOAD` | Loads a variable value |
| `BC_PRINT` | Displays a value |
| `BC_POP` | Removes a stack value |
| `BC_JUMP` | Unconditional jump |
| `BC_JUMP_IF_FALSE` | Conditional jump |
| `BC_CALL` | Calls a function |
| `BC_RETURN` | Returns from a function |

## 10. Error Handling

MiniRec includes error handling at different compiler stages.

### Lexical Errors

Examples:
- Invalid characters.
- Unsupported symbols.

### Syntax Errors

Examples:
- Missing semicolons.
- Missing parentheses.
- Missing braces.
- Invalid function declarations.
- Incomplete expressions.
- Unexpected tokens.

### Semantic Errors

Examples:
- Undefined variables.
- Duplicate function declarations.
- Undefined function calls.
- Incorrect function argument counts.

### Runtime Errors

Examples:
- Division by zero.
- Modulo by zero.
- Integer overflow.
- Stack overflow.
- Excessive recursion.
- Invalid bytecode metadata.

## 11. Resource Limits

The VM and compiler use fixed-size limits to protect against excessive resource usage.

Current VM limits:

| Resource | Limit |
|---|---:|
| VM stack size | 1000 |
| Frame size | 100 |
| Maximum call depth | 256 |

Additional limits are defined for compiler resources, including variables, functions, and bytecode instructions.

## 12. Project Structure

```text
MiniRec/
|
|-- include/
|   |-- ast.h
|   |-- bytecode.h
|   |-- common.h
|   |-- parser.h
|   |-- semantic.h
|   |-- vm.h
|
|-- src/
|   |-- ast.c
|   |-- lexer.c
|   |-- parser.c
|   |-- semantic.c
|   |-- bytecode.c
|   |-- vm.c
|   |-- main.c
|
|
|-- README.md
```

The testing scripts and reports should be included in the repository only after confirming their actual locations and filenames.

## 13. Requirements

- Windows, Linux, or another GCC-supported environment.
- GCC compiler.
- C11 support.
- Terminal or command-line interface.
- Python 3 for running the automated test scripts.

The project was developed and tested using GCC with the MSYS2 UCRT64 environment on Windows.

## 14. Compilation

From the project root directory, run:

```bash
gcc -Wall -Wextra -std=c11 -Iinclude \
src/main.c \
src/lexer.c \
src/ast.c \
src/parser.c \
src/semantic.c \
src/bytecode.c \
src/vm.c \
-o minirec.exe
```

## 15. Execution

Run the compiled program:

```bash
./minirec.exe
```

The compiler processes the source program configured in `src/main.c`, performs its compilation stages, and executes the generated bytecode when compilation succeeds.

## 16. Automated Testing

MiniRec includes automated tests for compiler functionality and error handling.

Test coverage includes:

- Invalid characters and malformed syntax.
- Missing parentheses, braces, and semicolons.
- Arithmetic and comparison operations.
- Nested loops and conditional statements.
- Function calls and multiple parameters.
- Recursive factorial and Fibonacci programs.
- Undefined variables and invalid function calls.
- Division by zero and modulo by zero.
- Integer overflow.
- Excessive recursion and VM stack overflow.
- Compiler resource limits.
- Invalid bytecode metadata.

### Test Results

The recorded Stage 13, Stage 14, and Stage 15 test runs achieved:

| Test Stage | Tests Passed |
|---|---:|
| Stage 13 | 11/11 |
| Stage 14 | 12/12 |
| Stage 15 | 12/12 |
| **Total** | **35/35** |

A separate valid-program execution test also successfully printed `30`.

These results demonstrate that the tested scenarios passed. They do not establish complete compiler correctness or guarantee the absence of memory-safety issues.

## 17. Concepts Demonstrated

This project demonstrates practical implementation of:

- Compiler construction.
- Lexical analysis.
- Recursive-descent parsing.
- Abstract Syntax Trees.
- Semantic analysis.
- Symbol tables and variable scopes.
- Intermediate representation and bytecode.
- Stack-based virtual machines.
- Function calls and activation records.
- Recursion.
- Runtime error handling.
- Automated software testing.
- C programming and memory management.

## 18. Future Improvements

Potential extensions include:

- Support for additional data types.
- Unary and logical operators.
- Better diagnostic messages with source locations.
- Source-file input instead of embedding source code in `main.c`.
- Bytecode debugging and inspection.
- Improved memory management and safety testing.
- Optimization of generated bytecode.
- Additional automated test coverage.

## 19. Author

**Project:** MiniRec – Mini Programming Language Compiler  
**Implementation Language:** C  
**Compiler Standard:** C11  
**Project Type:** System Programming / Compiler Construction

---

*MiniRec is an educational compiler project intended to demonstrate the internal working of a compiler and the execution of a custom programming language through a bytecode-based virtual machine.*#   M i n i R e c  
 