#ifndef LEXER_H
#define LEXER_H

#include "common.h"
#include "token.h"

typedef struct {
    const char* source;
    size_t length;
    size_t pos;
    int line;
    int column;
} Lexer;

void lexer_init(Lexer* lexer, const char* source);
Token lexer_next_token(Lexer* lexer);
// Returns a Vector of Token* (caller must free tokens and vector)
Vector lexer_tokenize(Lexer* lexer); 

#endif
