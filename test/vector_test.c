// gcc vector_test.c ../helpers/sorted_vector.c && ./a.out
#include <stdio.h>
#include <string.h>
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

    assert(binary_search(sorted, 4) == -1);
    assert(binary_search(sorted, 5) != -1);
    assert(binary_search(sorted, 0) == -1);
    assert(binary_search(sorted, 1) != -1);
    assert(binary_search(sorted, 15) == 7);
    assert(binary_search(sorted, 16)  == -1);

    sorted_vector_add(sorted, 14);
    assert(binary_search(sorted, 14) == 7);
    assert(binary_search(sorted, 15) == 8);

    return 0;
}

typedef struct TestStruct{
    int id;
    char name[16];
} TestStruct;

int GetId(TestStruct x){
    return x.id;
}

DefineVector(TestStruct);

int Generic_Sorted_Vector_Works_Properly(){
    Vector(TestStruct) sorted = {0};
    TestStruct x9;
    x9.id = 9;
    strcpy(x9.name, "Nine");
    generic_sorted_vector_add(sorted, x9, GetId);

    TestStruct x13;
    x13.id = 13;
    strcpy(x13.name, "Thirteen");
    generic_sorted_vector_add(sorted, x13, GetId);

    TestStruct x5;
    x5.id = 5;
    strcpy(x5.name, "Five");
    generic_sorted_vector_add(sorted, x5, GetId);

    TestStruct x1;
    x1.id = 1;
    strcpy(x1.name, "One");
    generic_sorted_vector_add(sorted, x1, GetId);

    TestStruct x7;
    x7.id = 7;
    strcpy(x7.name, "Seven");
    generic_sorted_vector_add(sorted, x7, GetId);

    TestStruct x11;
    x11.id = 11;
    strcpy(x11.name, "Eleven");
    generic_sorted_vector_add(sorted, x11, GetId);

    TestStruct x15;
    x15.id = 15;
    strcpy(x15.name, "Fifteen");
    generic_sorted_vector_add(sorted, x15, GetId);

    TestStruct x3;
    x3.id = 3;
    strcpy(x3.name, "Three");
    generic_sorted_vector_add(sorted, x3, GetId);


    assert(generic_binary_search(sorted, 4, GetId) == -1);
    assert(generic_binary_search(sorted, 5, GetId) == 2);
    assert(generic_binary_search(sorted, 0, GetId) == -1);
    assert(generic_binary_search(sorted, 1, GetId) == 0);
    assert(generic_binary_search(sorted, 15, GetId) == 7);
    assert(generic_binary_search(sorted, 16, GetId)  == -1);

    TestStruct x14;
    x14.id = 14;
    strcpy(x14.name, "Fourteen");
    generic_sorted_vector_add(sorted, x14, GetId);

    assert(generic_binary_search(sorted, 14, GetId) == 7);
    assert(generic_binary_search(sorted, 15, GetId) == 8);
    return 0;
}

int Intersection_Sorted_Vector_Works_Properly(){
    Vector(int) vector1 = {0};
    vector_add(vector1, 3);
    vector_add(vector1, 4);
    vector_add(vector1, 5);
    vector_add(vector1, 7);
    vector_add(vector1, 8);
    vector_add(vector1, 9);
    vector_add(vector1, 10);
    vector_add(vector1, 12);

    Vector(int) vector2 = {0};
    vector_add(vector2, 4);
    vector_add(vector2, 6);
    vector_add(vector2, 8);
    vector_add(vector2, 9);
    vector_add(vector2, 11);
    vector_add(vector2, 12);
    vector_add(vector2, 13);
    vector_add(vector2, 15);

    Vector(int) intersection = sorted_vector_intersection(int, vector1, vector2);

    assert(intersection.length == 4);

    return 0;
}

int main(){
    test(I_Can_Intitialize_A_Vector_Of_Integers, "I_Can_Intitialize_A_Vector_Of_Integers");
    test(Sorted_Vector_Works_Properly, "Sorted_Vector_Works_Properly");
    test(Generic_Sorted_Vector_Works_Properly, "Generic_Sorted_Vector_Works_Properly");
    test(Intersection_Sorted_Vector_Works_Properly, "Intersection_Sorted_Vector_Works_Properly");

    return 0;
}