//  gcc microwave_test.c ../day5/microwave.c ../helpers/sorted_vector.c && ./a.out
#include<stdio.h>
#include "test.h"
#include "../day5/microwave.h"
#include "../helpers/vector.h"

int I_Can_Parse_Buttons_Append(){
    MicrowaveButton button = ParseButton("[5]");

    assert(button.type == APPEND);
    assert(button.parameters[0] == 5);

    int result = ApplyButton(button, 5, __INT_MAX__);

    assert(result == 55);

    return 0;
}

int I_Can_Parse_Buttons_Multiply(){
    MicrowaveButton button = ParseButton("[*7]");

    assert(button.type == MULTIPLY);
    assert(button.parameters[0] == 7);

    int result = ApplyButton(button, 5, __INT_MAX__);

    assert(result == 35);

    return 0;
}

int I_Can_Parse_Buttons_Divide(){
    MicrowaveButton button = ParseButton("[/9]");

    assert(button.type == DIVIDE);
    assert(button.parameters[0] == 9);

    int result = ApplyButton(button, 55, __INT_MAX__);

    assert(result == 6);

    return 0;
}

int I_Can_Parse_Buttons_Replace(){
    MicrowaveButton button = ParseButton("[3->4]");

    assert(button.type == REPLACE);
    assert(button.parameters[0] == 3);
    assert(button.parameters[1] == 4);

    int result = ApplyButton(button, 313, __INT_MAX__);

    assert(result == 414);

    return 0;
}

int I_Can_Parse_Buttons_Octal(){
    MicrowaveButton button = ParseButton("[oct]");

    assert(button.type == OCTAL);

    int result1 = ApplyButton(button, 123, __INT_MAX__);
    assert(result1 == 173);

    int result2 = ApplyButton(button, 173, __INT_MAX__);
    assert(result2 == 255);

    return 0;
}

int I_Can_Parse_Buttons_Remove(){
    MicrowaveButton button = ParseButton("[bksp]");

    assert(button.type == REMOVE);

    assert(ApplyButton(button, 123, __INT_MAX__) == 12);

    return 0;
}

int I_Can_Parse_Buttons_NothingMatches(){
    MicrowaveButton button = ParseButton("[hello world]");

    assert(button.type == -1);

    return 0;
}

int Part1_Test(){
    Vector(MicrowaveButton) microwave = {0};

    vector_add(microwave, ParseButton("[9]"));
    vector_add(microwave, ParseButton("[*9]"));
    vector_add(microwave, ParseButton("[/2]"));
    vector_add(microwave, ParseButton("[1->9]"));
    vector_add(microwave, ParseButton("[oct]"));
    vector_add(microwave, ParseButton("[bksp]"));

    Vector(int) initialValues = {0};
    vector_add(initialValues, 0);

    Vector(int) firstValues = CalculateAllAvailableNumbers(microwave, initialValues, __INT_MAX__);
    Vector(int) secondValues = CalculateAllAvailableNumbers(microwave, firstValues, __INT_MAX__);
    Vector(int) thirdValues = CalculateAllAvailableNumbers(microwave, secondValues, __INT_MAX__);

    int total = 0;
    for(int i = 0; i<thirdValues.length; i += 1)
        total += thirdValues.array[i];

    assert(total == 4268);

    return 0;
}

int Part2_Test(){
    Vector(MicrowaveButton) microwave = {0};

    vector_add(microwave, ParseButton("[9]"));
    vector_add(microwave, ParseButton("[*9]"));
    vector_add(microwave, ParseButton("[/2]"));
    vector_add(microwave, ParseButton("[1->9]"));
    vector_add(microwave, ParseButton("[oct]"));
    vector_add(microwave, ParseButton("[bksp]"));

    Vector(int) values = {0};
    vector_add(values, 0);

    int maxNumber = 9999;
    int prevTotal;
    int total = 0;
    do {
        prevTotal = total;
        values = CalculateAllAvailableNumbers(microwave, values, maxNumber);
        total = 0;
        for(int i = 0; i<values.length; i += 1)
            total += values.array[i];
    } while (total != prevTotal);

    assert(total == 35332647);

    return 0;
}

int main(){
    test(I_Can_Parse_Buttons_Append, "I_Can_Parse_Buttons_Append");
    test(I_Can_Parse_Buttons_Multiply, "I_Can_Parse_Buttons_Multiply");
    test(I_Can_Parse_Buttons_Divide, "I_Can_Parse_Buttons_Divide");
    test(I_Can_Parse_Buttons_Replace, "I_Can_Parse_Buttons_Replace");
    test(I_Can_Parse_Buttons_Octal, "I_Can_Parse_Buttons_Octal");
    test(I_Can_Parse_Buttons_Remove, "I_Can_Parse_Buttons_Remove");
    test(I_Can_Parse_Buttons_NothingMatches, "I_Can_Parse_Buttons_NothingMatches");
    test(Part1_Test, "Part1_Test");
    test(Part2_Test, "Part2_Test");

    return 0;
}