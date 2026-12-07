#include<stdio.h>
#include<string.h>
#include "microwave.h"
#include "../helpers/sorted_vector.h"


Vector(int) GetRepresentationBase(int number, int base){
    if(number < base){
        Vector(int) result = {0};
        vector_add(result, number);
        return result;
    }
    Vector(int) result = GetRepresentationBase(number / base, base);
    vector_add(result, number % base);
    return result;
}

int ApplyAppendButton(MicrowaveButton button, int initialValue, int maxNumber){
    int result = 10 * initialValue + button.parameters[0];
    if(result > maxNumber)
        return initialValue;
    return result;
}

int ApplyMultiplyButton(MicrowaveButton button, int initialValue, int maxNumber){
    int result = initialValue * button.parameters[0];
    if(result > maxNumber)
        return initialValue;
    return result;
}

int ApplyDivideButton(MicrowaveButton button, int initialValue, int maxNumber){
    int result = initialValue / button.parameters[0];
    if(result > maxNumber)
        return initialValue;
    return result;
}

int ApplyReplaceButton(MicrowaveButton button, int initialValue, int maxNumber){
    Vector(int) decimal = GetRepresentationBase(initialValue, 10);
    int result = 0;
    for(int i = 0; i < decimal.length; i+=1){
        int digit = decimal.array[i];
        if(digit == button.parameters[0])
            digit = button.parameters[1];
        result *= 10;
        result += digit;
    }
    if(result > maxNumber)
        return initialValue;
    return result;
}

int ApplyOctalButton(MicrowaveButton button, int initialValue, int maxNumber){
    Vector(int) octal = GetRepresentationBase(initialValue, 8);
    int decimal = 0;
    for(int i = 0; i < octal.length; i+=1){
        decimal *= 10;
        decimal += octal.array[i];
    }
    if(decimal > maxNumber)
        return initialValue;
    return decimal;
}

int ApplyRemoveButton(MicrowaveButton button, int initialValue, int maxNumber){
    return initialValue / 10;
}

int ApplyButton(MicrowaveButton button, int initialValue, int maxNumber){
    switch(button.type){
        case APPEND:
            return ApplyAppendButton(button, initialValue, maxNumber);
        case MULTIPLY:
            return ApplyMultiplyButton(button, initialValue, maxNumber);
        case DIVIDE:
            return ApplyDivideButton(button, initialValue, maxNumber);
        case REPLACE:
            return ApplyReplaceButton(button, initialValue, maxNumber);
        case OCTAL:
            return ApplyOctalButton(button, initialValue, maxNumber);
        case REMOVE:
            return ApplyRemoveButton(button, initialValue, maxNumber);
        default:
            printf("Button type %d not recognized", (int) button.type);
            return initialValue;
    }
}

#define OctalButton "[oct]"
#define RemoveButton "[bksp]"

MicrowaveButton ParseButton(char *str){
    MicrowaveButton button = {0};
    if(strcasecmp(str, OctalButton) == 0){
        button.type = OCTAL;
        return button;
    }
    if(strcasecmp(str, RemoveButton )== 0){
        button.type = REMOVE;
        return button;
    }
    int parameter, secondParameter;
    if(sscanf(str, "[%d->%d]", &parameter, &secondParameter) == 2){
        button.type = REPLACE;
        button.parameters = realloc(button.parameters, 2 * sizeof(*button.parameters));
        button.parameters[0] = parameter;
        button.parameters[1] = secondParameter;
        return button;
    }
    if(sscanf(str, "[%d]", &parameter) == 1){
        button.type = APPEND;
        button.parameters = realloc(button.parameters, sizeof(*button.parameters));
        button.parameters[0] = parameter;
        return button;
    }
    if(sscanf(str, "[*%d]", &parameter) == 1){
        button.type = MULTIPLY;
        button.parameters = realloc(button.parameters, sizeof(*button.parameters));
        button.parameters[0] = parameter;
        return button;
    }
    if(sscanf(str, "[/%d]", &parameter) == 1){
        button.type = DIVIDE;
        button.parameters = realloc(button.parameters, sizeof(*button.parameters));
        button.parameters[0] = parameter;
        return button;
    }
    
    button.type = -1;
    return button;
}

Vector(int) CalculateAllAvailableNumbers(Vector(MicrowaveButton) microwave, Vector(int) values, int maxNumber){
    Vector(int) result = {0};
    for(int valueIndex = 0; valueIndex< values.length; valueIndex +=1 ){
        for(int buttonIndex = 0; buttonIndex < microwave.length; buttonIndex +=1){
            int newValue = ApplyButton(microwave.array[buttonIndex], values.array[valueIndex], maxNumber);
            if(binary_search(result, newValue) == -1)
                sorted_vector_add(result, newValue);
        }
    }
    return result;
}