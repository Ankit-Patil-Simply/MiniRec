
#ifndef AST_H
#define AST_H

typedef enum {
    AST_NUMBER,
    AST_VARIABLE,
    AST_BINARY,
    AST_CALL
} ASTNodeType;

typedef enum {
    OP_ADD,
    OP_SUBTRACT,
    OP_MULTIPLY,
    OP_DIVIDE,
    OP_MODULO,

    OP_EQUAL,
    OP_NOT_EQUAL,
    OP_LESS,
    OP_LESS_EQUAL,
    OP_GREATER,
    OP_GREATER_EQUAL
} OperatorType;

typedef struct ASTNode ASTNode;

struct ASTNode {
    ASTNodeType type;

    union {
        int number;
        char variable[64];

        struct {
            OperatorType op;
            ASTNode *left;
            ASTNode *right;
        } binary;

        struct {
            char name[64];
            ASTNode **arguments;
            int argument_count;
        } call;

    } data;
};

typedef enum {
    STMT_VAR_DECL,
    STMT_ASSIGN,
    STMT_PRINT,
    STMT_RETURN,
    STMT_IF,
    STMT_WHILE,
    STMT_BLOCK,
    STMT_EXPRESSION,
    STMT_FUNCTION
} StmtType;

typedef struct Stmt {
    StmtType type;

    union {
        struct {
            char name[64];
            ASTNode *initializer;
        } var_decl;

        struct {
            char name[64];
            ASTNode *value;
        } assign;

        ASTNode *print_expr;

        ASTNode *return_expr;

        struct {
            ASTNode *condition;
            struct Stmt *then_branch;
            struct Stmt *else_branch;
        } if_stmt;

        struct {
            ASTNode *condition;
            struct Stmt *body;
        } while_stmt;

        struct {
            struct Stmt *first;
        } block;

        struct {
        char name[64];
        char **parameters;
        int parameter_count;
        struct Stmt *body;
        } function;

        ASTNode *expression;

    } data;

    struct Stmt *next;

} Stmt;

Stmt *create_var_decl(const char *name, ASTNode *initializer);
Stmt *create_assignment(const char *name, ASTNode *value);
Stmt *create_print_stmt(ASTNode *expression);
Stmt *create_return_stmt(ASTNode *expression);
Stmt *create_if_stmt(ASTNode *condition, Stmt *then_branch,
                     Stmt *else_branch);
Stmt *create_while_stmt(ASTNode *condition, Stmt *body);
Stmt *create_block_stmt(Stmt *first);
Stmt *create_expression_stmt(ASTNode *expression);

void append_stmt(Stmt **first, Stmt *statement);
void free_stmt(Stmt *statement);
void print_stmt(Stmt *statement, int indent);

ASTNode *create_number(int value);
ASTNode *create_variable(const char *name);
ASTNode *create_binary(
    OperatorType op,
    ASTNode *left,
    ASTNode *right
);

void free_ast(ASTNode *node);
void print_ast(ASTNode *node, int indent);

ASTNode *create_call(char *name, ASTNode **arguments, int argument_count);

Stmt *create_function_stmt(
    char *name,
    char **parameters,
    int parameter_count,
    Stmt *body
);

#endif