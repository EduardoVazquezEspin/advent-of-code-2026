#include "vector.h"

int BinarySearch(Vector(int) vector, int value){    
    int min = 0;
    int max = vector.length - 1;
    while(min <= max){
        int mid = (min + max) / 2;
        int diff = vector.array[mid] - value;
        if(diff == 0)
            return mid;
        if(diff > 0)
            max = mid - 1;
        else 
            min = mid + 1;
    }
    return -1;
}

int sorted_vector_add(Vector(int) *vector, int value){
    if(BinarySearch(*vector, value) != -1)
        return 0;

    if(vector->length >= vector->capacity){ 
        if(vector->capacity == 0) vector->capacity = 256;
        else vector->capacity *= 2; 
        vector->array = realloc(vector->array, vector->capacity * sizeof(*vector->array)); 
    } 

    int position = vector->length;
    while(position > 0 && vector->array[position-1] > value){
        vector->array[position] = vector->array[position-1];
        position -= 1;
    }
    vector->array[position] = value;
    vector->length += 1;
}