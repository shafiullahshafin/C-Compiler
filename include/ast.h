#ifndef AST_H
#define AST_H

#include "common.h"

typedef enum {
    AST_PROGRAM,
    AST_FUNCTION,
    AST_RETURN_STATEMENT,
    AST_INTEGER_LITERAL,
    AST_CHAR_LITERAL,
    AST_STRING_LITERAL,
    AST_BINARY_EXPRESSION,
    AST_UNARY_EXPRESSION,
    AST_VARIABLE_DECLARATION,
    AST_VARIABLE_EXPR,
    AST_ASSIGNMENT_EXPR,
    AST_ARRAY_DECLARATION,
    AST_ARRAY_ACCESS_EXPR,
    AST_EXPRESSION_STATEMENT,
    AST_IF_STATEMENT,
    AST_WHILE_STATEMENT,
    AST_FOR_STATEMENT,
    AST_BREAK_STATEMENT,
    AST_CONTINUE_STATEMENT,
    AST_BLOCK,
    AST_CALL_EXPRESSION
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
} ASTNode;

typedef struct {
    ASTNode base;
    Vector functions; // Vector of Function*
    Vector globals;   // Vector of ASTNode* (VariableDeclaration/ArrayDeclaration)
} Program;

typedef struct {
    ASTNode base;
    char* name;
    Vector parameters; // Vector of char* (names)
    ASTNode* body; // Block*
} Function;

typedef struct {
    ASTNode base;
    Vector statements; // Vector of ASTNode*
} Block;

typedef struct {
    ASTNode base;
    ASTNode* returnValue;
} ReturnStatement;

typedef struct {
    ASTNode base;
    int value;
} IntegerLiteral;

typedef struct {
    ASTNode base;
    char value;
} CharLiteral;

typedef struct {
    ASTNode base;
    char* value;
} StringLiteral;

typedef enum {
    BINOP_ADD, BINOP_SUB, BINOP_MUL, BINOP_DIV,
    BINOP_EQUAL, BINOP_NOT_EQUAL,
    BINOP_LESS, BINOP_LESS_EQUAL,
    BINOP_GREATER, BINOP_GREATER_EQUAL
} BinaryOp;

typedef struct {
    ASTNode base;
    ASTNode* left;
    ASTNode* right;
    BinaryOp op;
} BinaryExpression;

typedef enum {
    UNOP_NEGATE,
    UNOP_NOT
} UnaryOp;

typedef struct {
    ASTNode base;
    ASTNode* operand;
    UnaryOp op;
} UnaryExpression;

typedef struct {
    ASTNode base;
    char* typeName;
    char* name;
    ASTNode* initializer;
} VariableDeclaration;

typedef struct {
    ASTNode base;
    char* name;
} VariableExpr;

typedef struct {
    ASTNode base;
    ASTNode* target;
    ASTNode* value;
} AssignmentExpr;

typedef struct {
    ASTNode base;
    char* typeName;
    char* name;
    int size;
    Vector elements; // Vector of ASTNode*
} ArrayDeclaration;

typedef struct {
    ASTNode base;
    char* name;
    ASTNode* index;
} ArrayAccessExpr;

typedef struct {
    ASTNode base;
    ASTNode* expression;
} ExpressionStatement;

typedef struct {
    ASTNode base;
    ASTNode* condition;
    ASTNode* thenBranch;
    ASTNode* elseBranch;
} IfStatement;

typedef struct {
    ASTNode base;
    ASTNode* condition;
    ASTNode* body;
} WhileStatement;

typedef struct {
    ASTNode base;
    ASTNode* initializer;
    ASTNode* condition;
    ASTNode* increment;
    ASTNode* body;
} ForStatement;

typedef struct {
    ASTNode base;
} BreakStatement;

typedef struct {
    ASTNode base;
} ContinueStatement;

typedef struct {
    ASTNode base;
    char* callee;
    Vector arguments; // Vector of ASTNode*
} CallExpression;

// Constructors
Program* create_program();
Function* create_function(char* name, ASTNode* body);
Block* create_block();
ReturnStatement* create_return_statement(ASTNode* returnValue);
IntegerLiteral* create_integer_literal(int value);
CharLiteral* create_char_literal(char value);
StringLiteral* create_string_literal(char* value);
BinaryExpression* create_binary_expression(ASTNode* left, ASTNode* right, BinaryOp op);
UnaryExpression* create_unary_expression(ASTNode* operand, UnaryOp op);
VariableDeclaration* create_variable_declaration(char* type, char* name, ASTNode* init);
VariableExpr* create_variable_expr(char* name);
AssignmentExpr* create_assignment_expr(ASTNode* target, ASTNode* value);
ArrayDeclaration* create_array_declaration(char* type, char* name, int size);
ArrayAccessExpr* create_array_access_expr(char* name, ASTNode* index);
ExpressionStatement* create_expression_statement(ASTNode* expr);
IfStatement* create_if_statement(ASTNode* cond, ASTNode* thenB, ASTNode* elseB);
WhileStatement* create_while_statement(ASTNode* cond, ASTNode* body);
ForStatement* create_for_statement(ASTNode* init, ASTNode* cond, ASTNode* incr, ASTNode* body);
BreakStatement* create_break_statement();
ContinueStatement* create_continue_statement();
CallExpression* create_call_expression(char* callee);

#endif
