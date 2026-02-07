#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// Vector implementation (dynamic array)
typedef struct {
    void** data;
    size_t size;
    size_t capacity;
} Vector;

void vector_init(Vector* vec);
void vector_push(Vector* vec, void* item);
void* vector_get(Vector* vec, size_t index);
void vector_free(Vector* vec);

// String utilities
char* strdup_safe(const char* str);

#endif
