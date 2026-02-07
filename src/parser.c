#include "parser.h"

static void advance(Parser* p) {
    p->current_token = p->next_token;
    p->next_token = lexer_next_token(p->lexer);
}

static bool match(Parser* p, TokenType type) {
    if (p->current_token.type == type) {
        advance(p);
        return true;
    }
    return false;
}

static void consume(Parser* p, TokenType type, const char* message) {
    if (p->current_token.type == type) {
        advance(p);
        return;
    }
    fprintf(stderr, "Error at line %d: %s (got %s)\n", 
            p->current_token.line, message, token_type_to_string(p->current_token.type));
    exit(1);
}

void parser_init(Parser* parser, Lexer* lexer) {
    parser->lexer = lexer;
    parser->current_token = lexer_next_token(lexer);
    parser->next_token = lexer_next_token(lexer);
}

// Forward declarations
static ASTNode* parse_statement(Parser* p);
static ASTNode* parse_expression(Parser* p);
static ASTNode* parse_block(Parser* p);
static ASTNode* parse_declaration(Parser* p);

static ASTNode* parse_primary(Parser* p) {
    if (match(p, TOKEN_INTEGER_LITERAL)) {
        return (ASTNode*)create_integer_literal(atoi(p->current_token.value));
    }
    return NULL;
}

// Helper functions for parser logic
static Token peek(Parser* p) {
    return p->current_token;
}

static Token peek_next(Parser* p) {
    return p->next_token;
}

static Token advance_token(Parser* p) {
    Token t = p->current_token;
    p->current_token = p->next_token;
    p->next_token = lexer_next_token(p->lexer);
    return t;
}

static bool check(Parser* p, TokenType type) {
    return p->current_token.type == type;
}

static ASTNode* parse_expression(Parser* p);

static ASTNode* parse_primary_expr(Parser* p) {
    if (check(p, TOKEN_INTEGER_LITERAL)) {
        Token t = advance_token(p);
        return (ASTNode*)create_integer_literal(atoi(t.value));
    }
    if (check(p, TOKEN_CHAR_LITERAL)) {
        Token t = advance_token(p);
        return (ASTNode*)create_char_literal(t.value[0]);
    }
    if (check(p, TOKEN_STRING_LITERAL)) {
        Token t = advance_token(p);
        return (ASTNode*)create_string_literal(t.value);
    }
    if (check(p, TOKEN_IDENTIFIER)) {
        Token t = advance_token(p);
        if (check(p, TOKEN_OPEN_PAREN)) {
            // Function call
            advance_token(p); // (
            CallExpression* call = create_call_expression(t.value);
            if (!check(p, TOKEN_CLOSE_PAREN)) {
                do {
                    vector_push(&call->arguments, parse_expression(p));
                } while (match(p, TOKEN_COMMA));
            }
            consume(p, TOKEN_CLOSE_PAREN, "Expect ')' after arguments");
            return (ASTNode*)call;
        }
        if (check(p, TOKEN_OPEN_BRACKET)) {
            // Array access
            advance_token(p); // [
            ASTNode* index = parse_expression(p);
            consume(p, TOKEN_CLOSE_BRACKET, "Expect ']' after index");
            return (ASTNode*)create_array_access_expr(t.value, index);
        }
        return (ASTNode*)create_variable_expr(t.value);
    }
    if (check(p, TOKEN_OPEN_PAREN)) {
        advance_token(p);
        ASTNode* expr = parse_expression(p);
        consume(p, TOKEN_CLOSE_PAREN, "Expect ')' after expression");
        return expr;
    }
    
    fprintf(stderr, "Unexpected token in primary: %s\n", token_type_to_string(p->current_token.type));
    exit(1);
}

static ASTNode* parse_unary(Parser* p) {
    if (check(p, TOKEN_MINUS)) {
        advance_token(p);
        ASTNode* right = parse_unary(p);
        return (ASTNode*)create_unary_expression(right, UNOP_NEGATE);
    }
    if (check(p, TOKEN_BANG)) {
        advance_token(p);
        ASTNode* right = parse_unary(p);
        return (ASTNode*)create_unary_expression(right, UNOP_NOT);
    }
    return parse_primary_expr(p);
}

static ASTNode* parse_term(Parser* p) {
    ASTNode* left = parse_unary(p);
    while (check(p, TOKEN_STAR) || check(p, TOKEN_SLASH)) {
        Token op = advance_token(p);
        ASTNode* right = parse_unary(p);
        BinaryOp bop = (op.type == TOKEN_STAR) ? BINOP_MUL : BINOP_DIV;
        left = (ASTNode*)create_binary_expression(left, right, bop);
    }
    return left;
}

static ASTNode* parse_additive(Parser* p) {
    ASTNode* left = parse_term(p);
    while (check(p, TOKEN_PLUS) || check(p, TOKEN_MINUS)) {
        Token op = advance_token(p);
        ASTNode* right = parse_term(p);
        BinaryOp bop = (op.type == TOKEN_PLUS) ? BINOP_ADD : BINOP_SUB;
        left = (ASTNode*)create_binary_expression(left, right, bop);
    }
    return left;
}

static ASTNode* parse_relational(Parser* p) {
    ASTNode* left = parse_additive(p);
    while (check(p, TOKEN_LESS) || check(p, TOKEN_LESS_EQUAL) || 
           check(p, TOKEN_GREATER) || check(p, TOKEN_GREATER_EQUAL)) {
        Token op = advance_token(p);
        ASTNode* right = parse_additive(p);
        BinaryOp bop;
        if (op.type == TOKEN_LESS) bop = BINOP_LESS;
        else if (op.type == TOKEN_LESS_EQUAL) bop = BINOP_LESS_EQUAL;
        else if (op.type == TOKEN_GREATER) bop = BINOP_GREATER;
        else bop = BINOP_GREATER_EQUAL;
        left = (ASTNode*)create_binary_expression(left, right, bop);
    }
    return left;
}

static ASTNode* parse_equality(Parser* p) {
    ASTNode* left = parse_relational(p);
    while (check(p, TOKEN_EQUAL_EQUAL) || check(p, TOKEN_BANG_EQUAL)) {
        Token op = advance_token(p);
        ASTNode* right = parse_relational(p);
        BinaryOp bop = (op.type == TOKEN_EQUAL_EQUAL) ? BINOP_EQUAL : BINOP_NOT_EQUAL;
        left = (ASTNode*)create_binary_expression(left, right, bop);
    }
    return left;
}

static ASTNode* parse_assignment(Parser* p) {
    ASTNode* expr = parse_equality(p);
    if (check(p, TOKEN_EQUAL)) {
        advance_token(p);
        ASTNode* value = parse_assignment(p); // Right-associative
        if (expr->type == AST_VARIABLE_EXPR || expr->type == AST_ARRAY_ACCESS_EXPR) {
            return (ASTNode*)create_assignment_expr(expr, value);
        }
        fprintf(stderr, "Invalid assignment target\n");
        exit(1);
    }
    return expr;
}

static ASTNode* parse_expression(Parser* p) {
    return parse_assignment(p);
}

static ASTNode* parse_statement(Parser* p) {
    if (check(p, TOKEN_KW_RETURN)) {
        advance_token(p);
        ASTNode* val = NULL;
        if (!check(p, TOKEN_SEMICOLON)) {
            val = parse_expression(p);
        }
        consume(p, TOKEN_SEMICOLON, "Expect ';' after return");
        return (ASTNode*)create_return_statement(val);
    }
    if (check(p, TOKEN_KW_IF)) {
        advance_token(p);
        consume(p, TOKEN_OPEN_PAREN, "Expect '(' after if");
        ASTNode* cond = parse_expression(p);
        consume(p, TOKEN_CLOSE_PAREN, "Expect ')' after if condition");
        ASTNode* thenB = parse_statement(p);
        ASTNode* elseB = NULL;
        if (check(p, TOKEN_KW_ELSE)) {
            advance_token(p);
            elseB = parse_statement(p);
        }
        return (ASTNode*)create_if_statement(cond, thenB, elseB);
    }
    if (check(p, TOKEN_KW_WHILE)) {
        advance_token(p);
        consume(p, TOKEN_OPEN_PAREN, "Expect '(' after while");
        ASTNode* cond = parse_expression(p);
        consume(p, TOKEN_CLOSE_PAREN, "Expect ')' after while condition");
        ASTNode* body = parse_statement(p);
        return (ASTNode*)create_while_statement(cond, body);
    }
    if (check(p, TOKEN_KW_FOR)) {
        advance_token(p);
        consume(p, TOKEN_OPEN_PAREN, "Expect '(' after for");
        ASTNode* init = NULL;
        if (check(p, TOKEN_SEMICOLON)) {
            advance_token(p);
        } else if (check(p, TOKEN_KW_INT) || check(p, TOKEN_KW_CHAR)) {
            init = parse_declaration(p);
        } else {
            init = (ASTNode*)create_expression_statement(parse_expression(p));
            consume(p, TOKEN_SEMICOLON, "Expect ';' after for init");
        }
        
        ASTNode* cond = NULL;
        if (!check(p, TOKEN_SEMICOLON)) cond = parse_expression(p);
        consume(p, TOKEN_SEMICOLON, "Expect ';' after for cond");
        
        ASTNode* incr = NULL;
        if (!check(p, TOKEN_CLOSE_PAREN)) incr = parse_expression(p);
        consume(p, TOKEN_CLOSE_PAREN, "Expect ')' after for clauses");
        
        ASTNode* body = parse_statement(p);
        return (ASTNode*)create_for_statement(init, cond, incr, body);
    }
    if (check(p, TOKEN_OPEN_BRACE)) {
        return parse_block(p);
    }
    if (check(p, TOKEN_KW_BREAK)) {
        advance_token(p);
        consume(p, TOKEN_SEMICOLON, "Expect ';'");
        return (ASTNode*)create_break_statement();
    }
    if (check(p, TOKEN_KW_CONTINUE)) {
        advance_token(p);
        consume(p, TOKEN_SEMICOLON, "Expect ';'");
        return (ASTNode*)create_continue_statement();
    }
    
    ASTNode* expr = parse_expression(p);
    consume(p, TOKEN_SEMICOLON, "Expect ';'");
    return (ASTNode*)create_expression_statement(expr);
}

static ASTNode* parse_block(Parser* p) {
    advance_token(p); // {
    Block* b = create_block();
    while (!check(p, TOKEN_CLOSE_BRACE) && !check(p, TOKEN_EOF)) {
        vector_push(&b->statements, parse_declaration(p));
    }
    consume(p, TOKEN_CLOSE_BRACE, "Expect '}'");
    return (ASTNode*)b;
}

static ASTNode* parse_declaration(Parser* p) {
    if (check(p, TOKEN_KW_INT) || check(p, TOKEN_KW_CHAR)) {
        Token typeTok = advance_token(p);
        char* type = typeTok.value; // "int" or "char"
        
        Token nameTok = advance_token(p); // Identifier
        if (nameTok.type != TOKEN_IDENTIFIER) {
             fprintf(stderr, "Expect identifier\n"); exit(1);
        }
        
        if (check(p, TOKEN_OPEN_BRACKET)) {
            // Array decl
            advance_token(p); // [
            Token sizeTok = advance_token(p);
            if (sizeTok.type != TOKEN_INTEGER_LITERAL) {
                 fprintf(stderr, "Expect integer size\n"); exit(1);
            }
            consume(p, TOKEN_CLOSE_BRACKET, "Expect ']'");
            
            ArrayDeclaration* arr = create_array_declaration(type, nameTok.value, atoi(sizeTok.value));
            
            if (check(p, TOKEN_EQUAL)) {
                advance_token(p); // =
                consume(p, TOKEN_OPEN_BRACE, "Expect '{' for array init");
                while (!check(p, TOKEN_CLOSE_BRACE)) {
                    vector_push(&arr->elements, parse_expression(p));
                    if (check(p, TOKEN_COMMA)) advance_token(p);
                }
                consume(p, TOKEN_CLOSE_BRACE, "Expect '}'");
            }
            consume(p, TOKEN_SEMICOLON, "Expect ';'");
            return (ASTNode*)arr;
        }
        
        ASTNode* init = NULL;
        if (check(p, TOKEN_EQUAL)) {
            advance_token(p);
            init = parse_expression(p);
        }
        consume(p, TOKEN_SEMICOLON, "Expect ';'");
        return (ASTNode*)create_variable_declaration(type, nameTok.value, init);
    }
    return parse_statement(p);
}

static Function* parse_function(Parser* p) {
    // Return type
    advance_token(p); // int/char
    Token nameTok = advance_token(p);
    consume(p, TOKEN_OPEN_PAREN, "Expect '('");
    
    // Create function now to store params
    // Wait, body is needed for creation.
    // I'll create incomplete and fill? Or create helper struct.
    // Let's modify create_function to take body later? No, I'll parse body then create.
    // But params need to be stored.
    
    Vector params; // char*
    vector_init(&params);
    
    if (!check(p, TOKEN_CLOSE_PAREN)) {
        do {
            Token typeTok = advance_token(p); // int/char
            Token paramName = advance_token(p);
            vector_push(&params, strdup_safe(paramName.value));
        } while (match(p, TOKEN_COMMA));
    }
    
    consume(p, TOKEN_CLOSE_PAREN, "Expect ')'");
    
    ASTNode* body = parse_block(p);
    Function* f = create_function(nameTok.value, body);
    f->parameters = params; // shallow copy of vector struct? Yes.
    return f;
}

static ASTNode* parse_global(Parser* p) {
    // Distinguish function vs global variable
    // Both start with type identifier
    Token type = p->current_token;
    Token name = p->next_token;
    
    Token typeTok = advance_token(p);
    Token nameTok = advance_token(p);
    
    if (check(p, TOKEN_OPEN_PAREN)) {
        // Function
        consume(p, TOKEN_OPEN_PAREN, "Expect '('");
        Vector params;
        vector_init(&params);
        if (!check(p, TOKEN_CLOSE_PAREN)) {
             do {
                 if (check(p, TOKEN_COMMA)) advance_token(p);
                 Token pt = advance_token(p);
                 Token pn = advance_token(p);
                 vector_push(&params, strdup_safe(pn.value));
             } while (check(p, TOKEN_COMMA));
        }
        consume(p, TOKEN_CLOSE_PAREN, "Expect ')'");
        ASTNode* body = parse_block(p);
        Function* f = create_function(nameTok.value, body);
        f->parameters = params;
        return (ASTNode*)f;
    } else {
        // Global Variable
        if (check(p, TOKEN_OPEN_BRACKET)) {
            advance_token(p);
            Token size = advance_token(p);
            consume(p, TOKEN_CLOSE_BRACKET, "Expect ']'");
            ArrayDeclaration* arr = create_array_declaration(typeTok.value, nameTok.value, atoi(size.value));
            // Init?
             if (check(p, TOKEN_EQUAL)) {
                advance_token(p); // =
                consume(p, TOKEN_OPEN_BRACE, "Expect '{' for array init");
                while (!check(p, TOKEN_CLOSE_BRACE)) {
                    vector_push(&arr->elements, parse_expression(p));
                    if (check(p, TOKEN_COMMA)) advance_token(p);
                }
                consume(p, TOKEN_CLOSE_BRACE, "Expect '}'");
            }
            consume(p, TOKEN_SEMICOLON, "Expect ';'");
            return (ASTNode*)arr;
        }
        
        ASTNode* init = NULL;
        if (check(p, TOKEN_EQUAL)) {
            advance_token(p);
            init = parse_expression(p);
        }
        consume(p, TOKEN_SEMICOLON, "Expect ';'");
        return (ASTNode*)create_variable_declaration(typeTok.value, nameTok.value, init);
    }
}

Program* parser_parse(Parser* p) {
    Program* prog = create_program();
    while (!check(p, TOKEN_EOF)) {
        ASTNode* node = parse_global(p);
        if (node->type == AST_FUNCTION) {
            vector_push(&prog->functions, node);
        } else {
            vector_push(&prog->globals, node);
        }
    }
    return prog;
}
