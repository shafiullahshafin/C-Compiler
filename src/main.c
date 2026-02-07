#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "lexer.h"
#include "parser.h"
#include "codegen.h"

char* read_file(const char* path) {
    FILE* file = fopen(path, "rb");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", path);
        exit(1);
    }
    
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    char* buffer = malloc(length + 1);
    if (!buffer) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }
    
    fread(buffer, 1, length, file);
    buffer[length] = '\0';
    
    fclose(file);
    return buffer;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source file>\n", argv[0]);
        return 1;
    }
    
    char* source = read_file(argv[1]);
    
    Lexer lexer;
    lexer_init(&lexer, source);
    
    Parser parser;
    parser_init(&parser, &lexer);
    
    Program* program = parser_parse(&parser);
    
    CodeGen codegen;
    codegen_init(&codegen, "output.s");
    codegen_generate(&codegen, program);
    codegen_close(&codegen);
    
    free(source);
    // Cleanup of AST/tokens skipped for simplicity as OS reclaims memory
    
    return 0;
}
