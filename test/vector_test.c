// gcc vector_test.c && ./a.out
#include <stdio.h>
#include "test.h"
#include "../helpers/vector.h"

int I_Can_Intitialize_A_Vector_Of_Integers(){
    Vector(int) vector = {0};
    vector.length = 0;

    for(int i = 0; i < 10; i++){
        vector_add(vector, i);
    }
        
    assert(vector.array[3] == 3);
    assert(vector.length == 10);
    assert(vector.capacity == 255);

    return 0;
}

int main(){
    test(I_Can_Intitialize_A_Vector_Of_Integers, "I_Can_Intitialize_A_Vector_Of_Integers");

    return 0;
}