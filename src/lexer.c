#include "lexer.h"
#include <ctype.h>

const char* token_type_to_string(TokenType type) {
    switch (type) {
        case TOKEN_KW_INT: return "KwInt";
        case TOKEN_KW_CHAR: return "KwChar";
        case TOKEN_KW_RETURN: return "KwReturn";
        case TOKEN_IDENTIFIER: return "Identifier";
        case TOKEN_INTEGER_LITERAL: return "IntegerLiteral";
        case TOKEN_CHAR_LITERAL: return "CharLiteral";
        case TOKEN_STRING_LITERAL: return "StringLiteral";
        case TOKEN_EOF: return "Eof";
        default: return "Unknown";
    }
}

void lexer_init(Lexer* lexer, const char* source) {
    lexer->source = source;
    lexer->length = strlen(source);
    lexer->pos = 0;
    lexer->line = 1;
    lexer->column = 1;
}

static char peek(Lexer* l, int offset) {
    if (l->pos + offset >= l->length) return '\0';
    return l->source[l->pos + offset];
}

static char advance(Lexer* l) {
    char current = peek(l, 0);
    l->pos++;
    if (current == '\n') {
        l->line++;
        l->column = 1;
    } else {
        l->column++;
    }
    return current;
}

static bool is_at_end(Lexer* l) {
    return l->pos >= l->length;
}

static Token make_token(Lexer* l, TokenType type, const char* value) {
    Token token;
    token.type = type;
    token.value = strdup_safe(value);
    token.line = l->line;
    token.column = l->column;
    return token;
}

static Token make_token_own(Lexer* l, TokenType type, char* value) {
    Token token;
    token.type = type;
    token.value = value;
    token.line = l->line;
    token.column = l->column;
    return token;
}

static Token scan_identifier_or_keyword(Lexer* l) {
    size_t start = l->pos;
    int line = l->line;
    int col = l->column;
    
    // Capture from current position
    char buffer[256];
    int len = 0;
    
    while (isalnum(peek(l, 0)) || peek(l, 0) == '_') {
        if (len < 255) buffer[len++] = advance(l);
        else advance(l); // overflow ignore
    }
    buffer[len] = '\0';
    
    TokenType type = TOKEN_IDENTIFIER;
    if (strcmp(buffer, "return") == 0) type = TOKEN_KW_RETURN;
    else if (strcmp(buffer, "if") == 0) type = TOKEN_KW_IF;
    else if (strcmp(buffer, "else") == 0) type = TOKEN_KW_ELSE;
    else if (strcmp(buffer, "while") == 0) type = TOKEN_KW_WHILE;
    else if (strcmp(buffer, "for") == 0) type = TOKEN_KW_FOR;
    else if (strcmp(buffer, "int") == 0) type = TOKEN_KW_INT;
    else if (strcmp(buffer, "char") == 0) type = TOKEN_KW_CHAR;
    else if (strcmp(buffer, "break") == 0) type = TOKEN_KW_BREAK;
    else if (strcmp(buffer, "continue") == 0) type = TOKEN_KW_CONTINUE;
    
    Token t;
    t.type = type;
    t.value = strdup_safe(buffer);
    t.line = line;
    t.column = col;
    return t;
}

static Token scan_number(Lexer* l) {
    char buffer[256];
    int len = 0;
    int line = l->line;
    int col = l->column;
    
    while (isdigit(peek(l, 0))) {
        if (len < 255) buffer[len++] = advance(l);
        else advance(l);
    }
    buffer[len] = '\0';
    
    Token t;
    t.type = TOKEN_INTEGER_LITERAL;
    t.value = strdup_safe(buffer);
    t.line = line;
    t.column = col;
    return t;
}

static Token scan_string(Lexer* l) {
    int line = l->line;
    int col = l->column;
    advance(l); // consume "
    
    // Dynamic string buffer needed
    size_t cap = 32;
    size_t len = 0;
    char* text = malloc(cap);
    
    while (peek(l, 0) != '"' && !is_at_end(l)) {
        char c = peek(l, 0);
        char val = c;
        if (c == '\\') {
            advance(l);
            char escape = advance(l);
            if (escape == 'n') val = '\n';
            else if (escape == 't') val = '\t';
            else if (escape == '"') val = '"';
            else if (escape == '\\') val = '\\';
            else val = escape;
        } else {
            advance(l);
        }
        
        if (len + 1 >= cap) {
            cap *= 2;
            text = realloc(text, cap);
        }
        text[len++] = val;
    }
    text[len] = '\0';
    
    if (is_at_end(l)) {
        Token t = {TOKEN_UNKNOWN, text, line, col};
        return t;
    }
    
    advance(l); // consume "
    
    Token t;
    t.type = TOKEN_STRING_LITERAL;
    t.value = text;
    t.line = line;
    t.column = col;
    return t;
}

static Token scan_char(Lexer* l) {
    int line = l->line;
    int col = l->column;
    advance(l); // consume '
    
    char c = advance(l);
    char val = c;
    if (c == '\\') {
        char escape = advance(l);
        if (escape == 'n') val = '\n';
        else if (escape == 't') val = '\t';
        else if (escape == '\'') val = '\'';
        else if (escape == '\\') val = '\\';
        else if (escape == '0') val = '\0';
        else val = escape;
    }
    
    if (peek(l, 0) != '\'') {
         // Error or unknown
         char* text = strdup_safe("?");
         Token t = {TOKEN_UNKNOWN, text, line, col};
         return t;
    }
    advance(l); // consume '
    
    char buffer[2] = {val, '\0'};
    Token t;
    t.type = TOKEN_CHAR_LITERAL;
    t.value = strdup_safe(buffer);
    t.line = line;
    t.column = col;
    return t;
}

Token lexer_next_token(Lexer* l) {
    while (!is_at_end(l)) {
        char c = peek(l, 0);
        if (isspace(c)) {
            advance(l);
            continue;
        }
        
        if (c == '/' && peek(l, 1) == '/') {
            while (peek(l, 0) != '\n' && !is_at_end(l)) advance(l);
            continue;
        }
        
        if (c == '/' && peek(l, 1) == '*') {
            advance(l); advance(l);
            while (!is_at_end(l)) {
                if (peek(l, 0) == '*' && peek(l, 1) == '/') {
                    advance(l); advance(l);
                    break;
                }
                advance(l);
            }
            continue;
        }

        if (isalpha(c) || c == '_') return scan_identifier_or_keyword(l);
        if (isdigit(c)) return scan_number(l);
        if (c == '"') return scan_string(l);
        if (c == '\'') return scan_char(l);

        int line = l->line;
        int col = l->column;
        advance(l);

        switch (c) {
            case '(': return (Token){TOKEN_OPEN_PAREN, strdup_safe("("), line, col};
            case ')': return (Token){TOKEN_CLOSE_PAREN, strdup_safe(")"), line, col};
            case '{': return (Token){TOKEN_OPEN_BRACE, strdup_safe("{"), line, col};
            case '}': return (Token){TOKEN_CLOSE_BRACE, strdup_safe("}"), line, col};
            case '[': return (Token){TOKEN_OPEN_BRACKET, strdup_safe("["), line, col};
            case ']': return (Token){TOKEN_CLOSE_BRACKET, strdup_safe("]"), line, col};
            case ',': return (Token){TOKEN_COMMA, strdup_safe(","), line, col};
            case ';': return (Token){TOKEN_SEMICOLON, strdup_safe(";"), line, col};
            case '+': return (Token){TOKEN_PLUS, strdup_safe("+"), line, col};
            case '-': return (Token){TOKEN_MINUS, strdup_safe("-"), line, col};
            case '*': return (Token){TOKEN_STAR, strdup_safe("*"), line, col};
            case '/': return (Token){TOKEN_SLASH, strdup_safe("/"), line, col};
            case '=': 
                if (peek(l, 0) == '=') { advance(l); return (Token){TOKEN_EQUAL_EQUAL, strdup_safe("=="), line, col}; }
                return (Token){TOKEN_EQUAL, strdup_safe("="), line, col};
            case '!':
                if (peek(l, 0) == '=') { advance(l); return (Token){TOKEN_BANG_EQUAL, strdup_safe("!="), line, col}; }
                return (Token){TOKEN_BANG, strdup_safe("!"), line, col};
            case '<':
                if (peek(l, 0) == '=') { advance(l); return (Token){TOKEN_LESS_EQUAL, strdup_safe("<="), line, col}; }
                return (Token){TOKEN_LESS, strdup_safe("<"), line, col};
            case '>':
                if (peek(l, 0) == '=') { advance(l); return (Token){TOKEN_GREATER_EQUAL, strdup_safe(">="), line, col}; }
                return (Token){TOKEN_GREATER, strdup_safe(">"), line, col};
            default: {
                char s[2] = {c, '\0'};
                return (Token){TOKEN_UNKNOWN, strdup_safe(s), line, col};
            }
        }
    }
    
    return (Token){TOKEN_EOF, strdup_safe(""), l->line, l->column};
}

Vector lexer_tokenize(Lexer* l) {
    Vector tokens;
    vector_init(&tokens);
    while (true) {
        Token t = lexer_next_token(l);
        Token* t_ptr = malloc(sizeof(Token));
        *t_ptr = t;
        vector_push(&tokens, t_ptr);
        if (t.type == TOKEN_EOF) break;
    }
    return tokens;
}
