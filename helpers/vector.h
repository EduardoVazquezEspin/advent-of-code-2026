#ifndef VECTOR
#define VECTOR
#include<stdlib.h>

#define Vector(T) vector_##T

#define DefineVector(T) \
    typedef struct Vector##T{ \
        T *array; \
        size_t length; \
        size_t capacity; \
    } vector_##T \

#define vector_add(vector, element) \
        if(vector.length >= vector.capacity){ \
            if(vector.capacity == 0) vector.capacity = 256; \
            else vector.capacity *= 2; \
            vector.array = realloc(vector.array, vector.capacity * sizeof(*vector.array)); \
        } \
        vector.array[vector.length] = element; \
        vector.length += 1; \

typedef struct VectorInt{
    int *array;
    size_t length;
    size_t capacity;
} vector_int;

typedef struct VectorChar{
    char *array;
    size_t length;
    size_t capacity;
} vector_char;

#endif