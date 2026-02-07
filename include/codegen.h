#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include "symbolTable.h"

typedef struct {
    FILE* output;
    SymbolTable symbolTable;
    int labelCounter;
    int stackOffset;
} CodeGen;

void codegen_init(CodeGen* cg, const char* outputFilename);
void codegen_generate(CodeGen* cg, Program* program);
void codegen_close(CodeGen* cg);

#endif
