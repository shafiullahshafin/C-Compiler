#include "codegen.h"

void codegen_init(CodeGen* cg, const char* outputFilename) {
    cg->output = fopen(outputFilename, "w");
    if (!cg->output) {
        fprintf(stderr, "Could not open output file %s\n", outputFilename);
        exit(1);
    }
    symbolTable_init(&cg->symbolTable);
    cg->labelCounter = 0;
    cg->stackOffset = 0;
}

void codegen_close(CodeGen* cg) {
    if (cg->output) fclose(cg->output);
}

// Forward declarations
static void generate_statement(CodeGen* cg, ASTNode* node, int breakLabel, int continueLabel);
static void generate_expression(CodeGen* cg, ASTNode* node);

static void generate_program(CodeGen* cg, Program* p) {
    fprintf(cg->output, ".global _main\n");
    fprintf(cg->output, ".align 2\n");
    
    // Globals in .data
    if (p->globals.size > 0) {
        fprintf(cg->output, ".data\n");
        for (size_t i = 0; i < p->globals.size; i++) {
            ASTNode* node = p->globals.data[i];
            if (node->type == AST_VARIABLE_DECLARATION) {
                    VariableDeclaration* var = (VariableDeclaration*)node;
                    fprintf(cg->output, "_%s:\n", var->name);
                    
                    int initValue = 0;
                    if (var->initializer && var->initializer->type == AST_INTEGER_LITERAL) {
                        initValue = ((IntegerLiteral*)var->initializer)->value;
                    }
                    
                    fprintf(cg->output, "    .long %d\n", initValue); 
                    symbolTable_insert(&cg->symbolTable, var->name, var->typeName, 0, true);
                } else if (node->type == AST_ARRAY_DECLARATION) {
                ArrayDeclaration* arr = (ArrayDeclaration*)node;
                fprintf(cg->output, "_%s:\n", arr->name);
                fprintf(cg->output, "    .zero %d\n", arr->size * 4);
                symbolTable_insert(&cg->symbolTable, arr->name, arr->typeName, 0, true);
            }
        }
        fprintf(cg->output, ".text\n");
    }

    for (size_t i = 0; i < p->functions.size; i++) {
        Function* f = (Function*)p->functions.data[i];
        
        fprintf(cg->output, "_%s:\n", f->name);
        // Prologue
        fprintf(cg->output, "    stp x29, x30, [sp, #-16]!\n");
        fprintf(cg->output, "    mov x29, sp\n");
        
        symbolTable_enter_scope(&cg->symbolTable);
        cg->stackOffset = 0;
        
        // Params
        for (size_t j = 0; j < f->parameters.size; j++) {
            char* paramName = f->parameters.data[j];
            
            if (j < 8) {
                // Spill register arg to local stack
                // We use 16-byte aligned push to maintain stack alignment
                fprintf(cg->output, "    str w%zu, [sp, #-16]!\n", j);
                cg->stackOffset -= 16;
                symbolTable_insert(&cg->symbolTable, paramName, "int", cg->stackOffset, false);
            } else {
                // Stack args
                // 9th arg (index 8) is at [x29, 16]
                // 10th arg (index 9) is at [x29, 24]
                int offset = 16 + (j - 8) * 8;
                symbolTable_insert(&cg->symbolTable, paramName, "int", offset, false);
            }
        }
        
        // Adjust cg->stackOffset is already done in loop for reg args.
        // No extra adjustment needed.


        generate_statement(cg, f->body, -1, -1);
        
        symbolTable_exit_scope(&cg->symbolTable);
    }
}

static void generate_statement(CodeGen* cg, ASTNode* node, int breakLabel, int continueLabel) {
    if (!node) return;
    switch (node->type) {
        case AST_BLOCK: {
            Block* b = (Block*)node;
            symbolTable_enter_scope(&cg->symbolTable);
            for (size_t i = 0; i < b->statements.size; i++) {
                generate_statement(cg, b->statements.data[i], breakLabel, continueLabel);
            }
            symbolTable_exit_scope(&cg->symbolTable);
            break;
        }
        case AST_RETURN_STATEMENT: {
            ReturnStatement* r = (ReturnStatement*)node;
            if (r->returnValue) {
                generate_expression(cg, r->returnValue);
            }
            // Epilogue
            fprintf(cg->output, "    mov sp, x29\n");
            fprintf(cg->output, "    ldp x29, x30, [sp], #16\n");
            fprintf(cg->output, "    ret\n");
            break;
        }
        case AST_EXPRESSION_STATEMENT: {
            ExpressionStatement* e = (ExpressionStatement*)node;
            generate_expression(cg, e->expression);
            break;
        }
        case AST_VARIABLE_DECLARATION: {
            VariableDeclaration* v = (VariableDeclaration*)node;
            if (v->initializer) {
                generate_expression(cg, v->initializer);
            } else {
                fprintf(cg->output, "    mov w0, #0\n");
            }
            fprintf(cg->output, "    str w0, [sp, #-16]!\n");
            cg->stackOffset -= 16;
            symbolTable_insert(&cg->symbolTable, v->name, v->typeName, cg->stackOffset, false);
            break;
        }
        case AST_ARRAY_DECLARATION: {
            ArrayDeclaration* a = (ArrayDeclaration*)node;
            int sizeBytes = a->size * 4;
            int alignedSize = (sizeBytes + 15) & ~15;
            fprintf(cg->output, "    sub sp, sp, #%d\n", alignedSize);
            cg->stackOffset -= alignedSize;
            symbolTable_insert(&cg->symbolTable, a->name, a->typeName, cg->stackOffset, false);
            
            // Init elements
            if (a->elements.size > 0) {
                 for (size_t i = 0; i < a->elements.size; i++) {
                     generate_expression(cg, a->elements.data[i]);
                     fprintf(cg->output, "    str w0, [sp, #%zu]\n", i * 4);
                 }
            }
            break;
        }
        case AST_IF_STATEMENT: {
            IfStatement* ifs = (IfStatement*)node;
            int elseLabel = cg->labelCounter++;
            int endLabel = cg->labelCounter++;
            
            generate_expression(cg, ifs->condition);
            fprintf(cg->output, "    cmp w0, #0\n");
            fprintf(cg->output, "    b.eq .L%d\n", elseLabel);
            
            generate_statement(cg, ifs->thenBranch, breakLabel, continueLabel);
            fprintf(cg->output, "    b .L%d\n", endLabel);
            
            fprintf(cg->output, ".L%d:\n", elseLabel);
            if (ifs->elseBranch) {
                generate_statement(cg, ifs->elseBranch, breakLabel, continueLabel);
            }
            fprintf(cg->output, ".L%d:\n", endLabel);
            break;
        }
        case AST_WHILE_STATEMENT: {
            WhileStatement* ws = (WhileStatement*)node;
            int startLabel = cg->labelCounter++;
            int endLabel = cg->labelCounter++;
            
            fprintf(cg->output, ".L%d:\n", startLabel);
            generate_expression(cg, ws->condition);
            fprintf(cg->output, "    cmp w0, #0\n");
            fprintf(cg->output, "    b.eq .L%d\n", endLabel);
            
            generate_statement(cg, ws->body, endLabel, startLabel);
            fprintf(cg->output, "    b .L%d\n", startLabel);
            
            fprintf(cg->output, ".L%d:\n", endLabel);
            break;
        }
        case AST_FOR_STATEMENT: {
            ForStatement* fs = (ForStatement*)node;
            int startLabel = cg->labelCounter++;
            int endLabel = cg->labelCounter++;
            int incrementLabel = cg->labelCounter++;
            
            symbolTable_enter_scope(&cg->symbolTable); // Scope for init var
            if (fs->initializer) generate_statement(cg, fs->initializer, -1, -1); // Decl or ExprStmt
            
            fprintf(cg->output, ".L%d:\n", startLabel);
            if (fs->condition) {
                generate_expression(cg, fs->condition);
                fprintf(cg->output, "    cmp w0, #0\n");
                fprintf(cg->output, "    b.eq .L%d\n", endLabel);
            }
            
            generate_statement(cg, fs->body, endLabel, incrementLabel);
            
            fprintf(cg->output, ".L%d:\n", incrementLabel);
            if (fs->increment) {
                generate_expression(cg, fs->increment);
            }
            fprintf(cg->output, "    b .L%d\n", startLabel);
            
            fprintf(cg->output, ".L%d:\n", endLabel);
            symbolTable_exit_scope(&cg->symbolTable);
            break;
        }
        case AST_BREAK_STATEMENT: {
            if (breakLabel != -1) {
                fprintf(cg->output, "    b .L%d\n", breakLabel);
            }
            break;
        }
        case AST_CONTINUE_STATEMENT: {
            if (continueLabel != -1) {
                fprintf(cg->output, "    b .L%d\n", continueLabel);
            }
            break;
        }
        default:
            break;
    }
}

static void print_escaped_string(FILE* out, const char* str) {
    fprintf(out, "\"");
    for (const char* p = str; *p; p++) {
        if (*p == '\n') fprintf(out, "\\n");
        else if (*p == '\t') fprintf(out, "\\t");
        else if (*p == '"') fprintf(out, "\\\"");
        else if (*p == '\\') fprintf(out, "\\\\");
        else fprintf(out, "%c", *p);
    }
    fprintf(out, "\"");
}

static void generate_expression(CodeGen* cg, ASTNode* node) {
    if (!node) return;
    switch (node->type) {
        case AST_INTEGER_LITERAL: {
            IntegerLiteral* i = (IntegerLiteral*)node;
            fprintf(cg->output, "    mov w0, #%d\n", i->value);
            break;
        }
        case AST_CHAR_LITERAL: {
            CharLiteral* c = (CharLiteral*)node;
            fprintf(cg->output, "    mov w0, #%d\n", (int)c->value);
            break;
        }
        case AST_STRING_LITERAL: {
            StringLiteral* s = (StringLiteral*)node;
            int label = cg->labelCounter++;
            fprintf(cg->output, "    .section __TEXT,__cstring,cstring_literals\n");
            fprintf(cg->output, "L.str%d:\n", label);
            fprintf(cg->output, "    .asciz ");
            print_escaped_string(cg->output, s->value);
            fprintf(cg->output, "\n");
            fprintf(cg->output, "    .text\n");
            fprintf(cg->output, "    adrp x0, L.str%d@PAGE\n", label);
            fprintf(cg->output, "    add x0, x0, L.str%d@PAGEOFF\n", label);
            break;
        }
        case AST_VARIABLE_EXPR: {
            VariableExpr* v = (VariableExpr*)node;
            SymbolInfo* sym = symbolTable_lookup(&cg->symbolTable, v->name);
            if (!sym) {
                fprintf(stderr, "Undefined variable: %s\n", v->name);
                exit(1);
            }
            if (sym->isGlobal) {
                fprintf(cg->output, "    adrp x1, _%s@PAGE\n", sym->name);
                fprintf(cg->output, "    add x1, x1, _%s@PAGEOFF\n", sym->name);
                fprintf(cg->output, "    ldr w0, [x1]\n");
            } else {
                fprintf(cg->output, "    ldr w0, [x29, #%d]\n", sym->stackOffset);
            }
            break;
        }
        case AST_ASSIGNMENT_EXPR: {
            AssignmentExpr* a = (AssignmentExpr*)node;
            generate_expression(cg, a->value);
            
            // Target
            if (a->target->type == AST_VARIABLE_EXPR) {
                VariableExpr* v = (VariableExpr*)a->target;
                SymbolInfo* sym = symbolTable_lookup(&cg->symbolTable, v->name);
                if (!sym) { fprintf(stderr, "Undefined: %s\n", v->name); exit(1); }
                
                if (sym->isGlobal) {
                     fprintf(cg->output, "    str w0, [sp, #-16]!\n"); // Save value
                     fprintf(cg->output, "    adrp x1, _%s@PAGE\n", sym->name);
                     fprintf(cg->output, "    add x1, x1, _%s@PAGEOFF\n", sym->name);
                     fprintf(cg->output, "    ldr w0, [sp], #16\n"); // Restore
                     fprintf(cg->output, "    str w0, [x1]\n");
                } else {
                     fprintf(cg->output, "    str w0, [x29, #%d]\n", sym->stackOffset);
                }
            } else if (a->target->type == AST_ARRAY_ACCESS_EXPR) {
                ArrayAccessExpr* arr = (ArrayAccessExpr*)a->target;
                SymbolInfo* sym = symbolTable_lookup(&cg->symbolTable, arr->name);
                if (!sym) { fprintf(stderr, "Undefined: %s\n", arr->name); exit(1); }
                
                fprintf(cg->output, "    str w0, [sp, #-16]!\n"); // Save Value
                
                generate_expression(cg, arr->index); // Index in w0
                fprintf(cg->output, "    lsl w0, w0, #2\n"); // *4
                fprintf(cg->output, "    sxtw x0, w0\n");
                
                if (sym->isGlobal) {
                     fprintf(cg->output, "    adrp x1, _%s@PAGE\n", sym->name);
                     fprintf(cg->output, "    add x1, x1, _%s@PAGEOFF\n", sym->name);
                     fprintf(cg->output, "    add x1, x1, x0\n"); // Addr
                } else {
                     fprintf(cg->output, "    add x1, x29, #%d\n", sym->stackOffset);
                     fprintf(cg->output, "    add x1, x1, x0\n");
                }
                
                fprintf(cg->output, "    ldr w0, [sp], #16\n"); // Restore Value
                fprintf(cg->output, "    str w0, [x1]\n");
            }
            break;
        }
        case AST_BINARY_EXPRESSION: {
            BinaryExpression* b = (BinaryExpression*)node;
            generate_expression(cg, b->left);
            fprintf(cg->output, "    str w0, [sp, #-16]!\n");
            generate_expression(cg, b->right);
            fprintf(cg->output, "    ldr w1, [sp], #16\n");
            
            switch (b->op) {
                case BINOP_ADD: fprintf(cg->output, "    add w0, w1, w0\n"); break;
                case BINOP_SUB: fprintf(cg->output, "    sub w0, w1, w0\n"); break;
                case BINOP_MUL: fprintf(cg->output, "    mul w0, w1, w0\n"); break;
                case BINOP_DIV: fprintf(cg->output, "    sdiv w0, w1, w0\n"); break;
                case BINOP_EQUAL: 
                    fprintf(cg->output, "    cmp w1, w0\n"); 
                    fprintf(cg->output, "    cset w0, eq\n"); break;
                case BINOP_NOT_EQUAL:
                    fprintf(cg->output, "    cmp w1, w0\n"); 
                    fprintf(cg->output, "    cset w0, ne\n"); break;
                case BINOP_LESS:
                    fprintf(cg->output, "    cmp w1, w0\n"); 
                    fprintf(cg->output, "    cset w0, lt\n"); break;
                case BINOP_LESS_EQUAL:
                    fprintf(cg->output, "    cmp w1, w0\n"); 
                    fprintf(cg->output, "    cset w0, le\n"); break;
                case BINOP_GREATER:
                    fprintf(cg->output, "    cmp w1, w0\n"); 
                    fprintf(cg->output, "    cset w0, gt\n"); break;
                case BINOP_GREATER_EQUAL:
                    fprintf(cg->output, "    cmp w1, w0\n"); 
                    fprintf(cg->output, "    cset w0, ge\n"); break;
            }
            break;
        }
        case AST_CALL_EXPRESSION: {
            CallExpression* c = (CallExpression*)node;
            bool isPrintf = (strcmp(c->callee, "printf") == 0);
            
            if (isPrintf) {
                // Apple printf (variadic) convention: args on stack (except fmt string in x0)
                int argCount = c->arguments.size;
                int stackArgs = (argCount > 1) ? argCount - 1 : 0;
                int stackSize = (stackArgs * 8 + 15) & ~15;
                
                if (stackSize > 0) fprintf(cg->output, "    sub sp, sp, #%d\n", stackSize);
                
                for (int i = 1; i < argCount; i++) {
                    generate_expression(cg, c->arguments.data[i]);
                    fprintf(cg->output, "    sxtw x0, w0\n"); // Extend to 64-bit
                    
                    ASTNode* arg = c->arguments.data[i];
                    if (arg->type == AST_STRING_LITERAL) {
                        // String literal address is already in x0
                    }
                    fprintf(cg->output, "    str x0, [sp, #%d]\n", (i - 1) * 8);
                }
                
                if (argCount > 0) {
                    generate_expression(cg, c->arguments.data[0]); // Format string
                }
                
                fprintf(cg->output, "    bl _printf\n");
                if (stackSize > 0) fprintf(cg->output, "    add sp, sp, #%d\n", stackSize);
            } else {
                // Standard AAPCS64 convention
                int argCount = c->arguments.size;
                int regArgs = argCount > 8 ? 8 : argCount;
                int stackArgs = argCount > 8 ? argCount - 8 : 0;
                
                // Stack args
                int stackSize = (stackArgs * 8 + 15) & ~15;
                if (stackSize > 0) fprintf(cg->output, "    sub sp, sp, #%d\n", stackSize);
                
                for (int i = 0; i < stackArgs; i++) {
                    int argIdx = 8 + i;
                    generate_expression(cg, c->arguments.data[argIdx]);
                    fprintf(cg->output, "    str w0, [sp, #%d]\n", i * 8);
                }
                
                // Register args (saved to stack to preserve order during evaluation)
                for (int i = 0; i < regArgs; i++) {
                    generate_expression(cg, c->arguments.data[i]);
                    fprintf(cg->output, "    str w0, [sp, #-16]!\n");
                }
                
                // Pop into registers
                for (int i = regArgs - 1; i >= 0; i--) {
                    fprintf(cg->output, "    ldr w%d, [sp], #16\n", i);
                }
                
                fprintf(cg->output, "    bl _%s\n", c->callee);
                if (stackSize > 0) fprintf(cg->output, "    add sp, sp, #%d\n", stackSize);
            }
            break;
        }
        case AST_UNARY_EXPRESSION: {
            UnaryExpression* u = (UnaryExpression*)node;
            generate_expression(cg, u->operand);
            if (u->op == UNOP_NEGATE) {
                fprintf(cg->output, "    neg w0, w0\n");
            } else if (u->op == UNOP_NOT) {
                fprintf(cg->output, "    cmp w0, #0\n");
                fprintf(cg->output, "    cset w0, eq\n");
            }
            break;
        }
        case AST_ARRAY_ACCESS_EXPR: {
            ArrayAccessExpr* arr = (ArrayAccessExpr*)node;
            SymbolInfo* sym = symbolTable_lookup(&cg->symbolTable, arr->name);
            if (!sym) { fprintf(stderr, "Undefined: %s\n", arr->name); exit(1); }
            
            generate_expression(cg, arr->index);
            fprintf(cg->output, "    lsl w0, w0, #2\n");
            fprintf(cg->output, "    sxtw x0, w0\n");
            
            if (sym->isGlobal) {
                fprintf(cg->output, "    adrp x1, _%s@PAGE\n", sym->name);
                fprintf(cg->output, "    add x1, x1, _%s@PAGEOFF\n", sym->name);
                fprintf(cg->output, "    add x1, x1, x0\n");
                fprintf(cg->output, "    ldr w0, [x1]\n");
            } else {
                fprintf(cg->output, "    add x1, x29, #%d\n", sym->stackOffset);
                fprintf(cg->output, "    ldr w0, [x1, x0]\n");
            }
            break;
        }
        default: break;
    }
}

void codegen_generate(CodeGen* cg, Program* p) {
    generate_program(cg, p);
}
