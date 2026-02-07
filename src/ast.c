#include "ast.h"

static void* alloc_node(size_t size, ASTNodeType type) {
    ASTNode* node = malloc(size);
    if (!node) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }
    node->type = type;
    return node;
}

Program* create_program() {
    Program* p = alloc_node(sizeof(Program), AST_PROGRAM);
    vector_init(&p->functions);
    vector_init(&p->globals);
    return p;
}

Function* create_function(char* name, ASTNode* body) {
    Function* f = alloc_node(sizeof(Function), AST_FUNCTION);
    f->name = strdup_safe(name);
    vector_init(&f->parameters);
    f->body = body;
    return f;
}

Block* create_block() {
    Block* b = alloc_node(sizeof(Block), AST_BLOCK);
    vector_init(&b->statements);
    return b;
}

ReturnStatement* create_return_statement(ASTNode* returnValue) {
    ReturnStatement* r = alloc_node(sizeof(ReturnStatement), AST_RETURN_STATEMENT);
    r->returnValue = returnValue;
    return r;
}

IntegerLiteral* create_integer_literal(int value) {
    IntegerLiteral* i = alloc_node(sizeof(IntegerLiteral), AST_INTEGER_LITERAL);
    i->value = value;
    return i;
}

CharLiteral* create_char_literal(char value) {
    CharLiteral* c = alloc_node(sizeof(CharLiteral), AST_CHAR_LITERAL);
    c->value = value;
    return c;
}

StringLiteral* create_string_literal(char* value) {
    StringLiteral* s = alloc_node(sizeof(StringLiteral), AST_STRING_LITERAL);
    s->value = strdup_safe(value);
    return s;
}

BinaryExpression* create_binary_expression(ASTNode* left, ASTNode* right, BinaryOp op) {
    BinaryExpression* b = alloc_node(sizeof(BinaryExpression), AST_BINARY_EXPRESSION);
    b->left = left;
    b->right = right;
    b->op = op;
    return b;
}

UnaryExpression* create_unary_expression(ASTNode* operand, UnaryOp op) {
    UnaryExpression* u = alloc_node(sizeof(UnaryExpression), AST_UNARY_EXPRESSION);
    u->operand = operand;
    u->op = op;
    return u;
}

VariableDeclaration* create_variable_declaration(char* type, char* name, ASTNode* init) {
    VariableDeclaration* v = alloc_node(sizeof(VariableDeclaration), AST_VARIABLE_DECLARATION);
    v->typeName = strdup_safe(type);
    v->name = strdup_safe(name);
    v->initializer = init;
    return v;
}

VariableExpr* create_variable_expr(char* name) {
    VariableExpr* v = alloc_node(sizeof(VariableExpr), AST_VARIABLE_EXPR);
    v->name = strdup_safe(name);
    return v;
}

AssignmentExpr* create_assignment_expr(ASTNode* target, ASTNode* value) {
    AssignmentExpr* a = alloc_node(sizeof(AssignmentExpr), AST_ASSIGNMENT_EXPR);
    a->target = target;
    a->value = value;
    return a;
}

ArrayDeclaration* create_array_declaration(char* type, char* name, int size) {
    ArrayDeclaration* a = alloc_node(sizeof(ArrayDeclaration), AST_ARRAY_DECLARATION);
    a->typeName = strdup_safe(type);
    a->name = strdup_safe(name);
    a->size = size;
    vector_init(&a->elements);
    return a;
}

ArrayAccessExpr* create_array_access_expr(char* name, ASTNode* index) {
    ArrayAccessExpr* a = alloc_node(sizeof(ArrayAccessExpr), AST_ARRAY_ACCESS_EXPR);
    a->name = strdup_safe(name);
    a->index = index;
    return a;
}

ExpressionStatement* create_expression_statement(ASTNode* expr) {
    ExpressionStatement* e = alloc_node(sizeof(ExpressionStatement), AST_EXPRESSION_STATEMENT);
    e->expression = expr;
    return e;
}

IfStatement* create_if_statement(ASTNode* cond, ASTNode* thenB, ASTNode* elseB) {
    IfStatement* i = alloc_node(sizeof(IfStatement), AST_IF_STATEMENT);
    i->condition = cond;
    i->thenBranch = thenB;
    i->elseBranch = elseB;
    return i;
}

WhileStatement* create_while_statement(ASTNode* cond, ASTNode* body) {
    WhileStatement* w = alloc_node(sizeof(WhileStatement), AST_WHILE_STATEMENT);
    w->condition = cond;
    w->body = body;
    return w;
}

ForStatement* create_for_statement(ASTNode* init, ASTNode* cond, ASTNode* incr, ASTNode* body) {
    ForStatement* f = alloc_node(sizeof(ForStatement), AST_FOR_STATEMENT);
    f->initializer = init;
    f->condition = cond;
    f->increment = incr;
    f->body = body;
    return f;
}

BreakStatement* create_break_statement() {
    BreakStatement* b = alloc_node(sizeof(BreakStatement), AST_BREAK_STATEMENT);
    return b;
}

ContinueStatement* create_continue_statement() {
    ContinueStatement* c = alloc_node(sizeof(ContinueStatement), AST_CONTINUE_STATEMENT);
    return c;
}

CallExpression* create_call_expression(char* callee) {
    CallExpression* c = alloc_node(sizeof(CallExpression), AST_CALL_EXPRESSION);
    c->callee = strdup_safe(callee);
    vector_init(&c->arguments);
    return c;
}
