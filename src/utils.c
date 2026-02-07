#include "common.h"

void vector_init(Vector* vec) {
    vec->data = NULL;
    vec->size = 0;
    vec->capacity = 0;
}

void vector_push(Vector* vec, void* item) {
    if (vec->size >= vec->capacity) {
        vec->capacity = vec->capacity == 0 ? 8 : vec->capacity * 2;
        vec->data = realloc(vec->data, vec->capacity * sizeof(void*));
        if (!vec->data) {
            fprintf(stderr, "Out of memory\n");
            exit(1);
        }
    }
    vec->data[vec->size++] = item;
}

void* vector_get(Vector* vec, size_t index) {
    if (index >= vec->size) return NULL;
    return vec->data[index];
}

void vector_free(Vector* vec) {
    free(vec->data);
    vec->data = NULL;
    vec->size = 0;
    vec->capacity = 0;
}

char* strdup_safe(const char* str) {
    if (!str) return NULL;
    char* copy = strdup(str);
    if (!copy) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }
    return copy;
}
