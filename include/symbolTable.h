#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include "common.h"

typedef struct {
    char* name;
    char* type;
    int stackOffset;
    bool isGlobal;
} SymbolInfo;

typedef struct ScopeTable {
    // Hash map would be better, but for simplicity I'll use Vector of SymbolInfo*
    // O(N) lookup per scope is fine for small scopes.
    Vector symbols; 
    struct ScopeTable* parent;
} ScopeTable;

typedef struct {
    ScopeTable* currentScope;
} SymbolTable;

void symbolTable_init(SymbolTable* st);
void symbolTable_enter_scope(SymbolTable* st);
void symbolTable_exit_scope(SymbolTable* st);
bool symbolTable_insert(SymbolTable* st, const char* name, const char* type, int offset, bool isGlobal);
SymbolInfo* symbolTable_lookup(SymbolTable* st, const char* name);

#endif
