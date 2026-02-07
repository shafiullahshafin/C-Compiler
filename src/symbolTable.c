#include "symbolTable.h"

static ScopeTable* create_scope(ScopeTable* parent) {
    ScopeTable* scope = malloc(sizeof(ScopeTable));
    vector_init(&scope->symbols);
    scope->parent = parent;
    return scope;
}

static void free_scope(ScopeTable* scope) {
    for (size_t i = 0; i < scope->symbols.size; i++) {
        SymbolInfo* sym = scope->symbols.data[i];
        free(sym->name);
        free(sym->type);
        free(sym);
    }
    vector_free(&scope->symbols);
    free(scope);
}

void symbolTable_init(SymbolTable* st) {
    st->currentScope = create_scope(NULL);
}

void symbolTable_enter_scope(SymbolTable* st) {
    st->currentScope = create_scope(st->currentScope);
}

void symbolTable_exit_scope(SymbolTable* st) {
    if (st->currentScope->parent) {
        ScopeTable* parent = st->currentScope->parent;
        free_scope(st->currentScope);
        st->currentScope = parent;
    }
}

bool symbolTable_insert(SymbolTable* st, const char* name, const char* type, int offset, bool isGlobal) {
    // Check duplication in current scope
    for (size_t i = 0; i < st->currentScope->symbols.size; i++) {
        SymbolInfo* s = st->currentScope->symbols.data[i];
        if (strcmp(s->name, name) == 0) return false;
    }
    
    SymbolInfo* sym = malloc(sizeof(SymbolInfo));
    sym->name = strdup_safe(name);
    sym->type = strdup_safe(type);
    sym->stackOffset = offset;
    sym->isGlobal = isGlobal;
    vector_push(&st->currentScope->symbols, sym);
    return true;
}

SymbolInfo* symbolTable_lookup(SymbolTable* st, const char* name) {
    ScopeTable* scope = st->currentScope;
    while (scope) {
        for (size_t i = 0; i < scope->symbols.size; i++) {
            SymbolInfo* s = scope->symbols.data[i];
            if (strcmp(s->name, name) == 0) return s;
        }
        scope = scope->parent;
    }
    return NULL;
}
