// gcc vector_test.c ../helpers/sorted_vector.c && ./a.out
#include <stdio.h>
#include "test.h"
#include "../helpers/vector.h"
#include "../helpers/sorted_vector.h"

int I_Can_Intitialize_A_Vector_Of_Integers(){
    Vector(int) vector = {0};
    vector.length = 0;

    for(int i = 0; i < 10; i++){
        vector_add(vector, i);
    }
        
    assert(vector.array[3] == 3);
    assert(vector.length == 10);
    assert(vector.capacity == 256);

    return 0;
}

int Sorted_Vector_Works_Properly(){
    Vector(int) sorted = {0};

    vector_add(sorted, 1);
    vector_add(sorted, 3);
    vector_add(sorted, 5);
    vector_add(sorted, 7);
    vector_add(sorted, 9);
    vector_add(sorted, 11);
    vector_add(sorted, 13);
    vector_add(sorted, 15);

    assert(BinarySearch(sorted, 4) == -1);
    assert(BinarySearch(sorted, 5) != -1);
    assert(BinarySearch(sorted, 0) == -1);
    assert(BinarySearch(sorted, 1) != -1);
    assert(BinarySearch(sorted, 15) == 7);
    assert(BinarySearch(sorted, 16)  == -1);

    sorted_vector_add(&sorted, 14);
    assert(BinarySearch(sorted, 14) == 7);
    assert(BinarySearch(sorted, 15) == 8);

    return 0;
}

int main(){
    test(I_Can_Intitialize_A_Vector_Of_Integers, "I_Can_Intitialize_A_Vector_Of_Integers");
    test(Sorted_Vector_Works_Properly, "Sorted_Vector_Works_Properly");

    return 0;
}