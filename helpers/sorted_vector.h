#include "vector.h"

#ifndef SORTED_VECTOR
#define SORTED_VECTOR

#define binary_search(vector, value) \
    ({ \
        int _binary_search__min = 0; \
        int _binary_search__max = vector.length -1; \
        int _binary_search__result = -1; \
        while(_binary_search__min <= _binary_search__max && _binary_search__result == -1){\
            int _binary_search__mid = (_binary_search__min + _binary_search__max) / 2; \
            int _binary_search__diff = vector.array[_binary_search__mid] - value; \
            if(_binary_search__diff == 0) { \
                _binary_search__result = _binary_search__mid; \
            } else if (_binary_search__diff > 0){ \
                _binary_search__max = _binary_search__mid - 1; \
            } else { \
                _binary_search__min = _binary_search__mid + 1; \
            } \
        } \
        _binary_search__result; \
    })


#define generic_binary_search(vector, value, projection) \
    ({ \
        int _binary_search__min = 0; \
        int _binary_search__max = vector.length -1; \
        int _binary_search__result = -1; \
        while(_binary_search__min <= _binary_search__max && _binary_search__result == -1){\
            int _binary_search__mid = (_binary_search__min + _binary_search__max) / 2; \
            int _binary_search__diff = projection(vector.array[_binary_search__mid]) - value; \
            if(_binary_search__diff == 0) { \
                _binary_search__result = _binary_search__mid; \
            } else if (_binary_search__diff > 0){ \
                _binary_search__max = _binary_search__mid - 1; \
            } else { \
                _binary_search__min = _binary_search__mid + 1; \
            } \
        } \
        _binary_search__result; \
    })


#define sorted_vector_add(vector, value) \
    ({ \
        if(vector.length >= vector.capacity){ \
            if(vector.capacity == 0) vector.capacity = 256; \
            else vector.capacity *= 2; \
            vector.array = realloc(vector.array, vector.capacity * sizeof(*vector.array)); \
        }  \
        int position = vector.length; \
        while(position > 0 && vector.array[position-1] > value){ \
            vector.array[position] = vector.array[position-1]; \
            position -= 1; \
        } \
        vector.array[position] = value; \
        vector.length += 1; \
        position; \
    })

#define generic_sorted_vector_add(vector, value, projection) \
    ({ \
        if(vector.length >= vector.capacity){ \
            if(vector.capacity == 0) vector.capacity = 256; \
            else vector.capacity *= 2; \
            vector.array = realloc(vector.array, vector.capacity * sizeof(*vector.array)); \
        }  \
        int position = vector.length; \
        while(position > 0 && projection(vector.array[position-1]) > projection(value)){ \
            vector.array[position] = vector.array[position-1]; \
            position -= 1; \
        } \
        vector.array[position] = value; \
        vector.length += 1; \
        position; \
    })    

#define sorted_vector_intersection(T, vector1, vector2) \
    ({  \
        Vector(T) result = {0}; \
        int index1 = 0; \
        int index2 = 0; \
        while(index1 < vector1.length && index2 < vector2.length){ \
            if(vector1.array[index1] == vector2.array[index2]){ \
                if(result.length >= result.capacity){ \
                    if(result.capacity == 0) result.capacity = 256; \
                    else result.capacity *= 2; \
                    result.array = realloc(result.array, result.capacity * sizeof(*result.array)); \
                } \
                result.array[result.length] = vector1.array[index1]; \
                result.length += 1; \
                index1 += 1; \
                index2 += 1; \
            } else if(vector1.array[index1] > vector2.array[index2]) { \
                index2 += 1;\
            } else { \
                index1 += 1; \
            } \
        } \
        result; \
    })

#endif