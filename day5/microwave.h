#include"../helpers/vector.h"

typedef enum MicrowaveButtonType {
    APPEND,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCTAL,
    REMOVE
} MicrowaveButtonType;

typedef struct MicrowaveButton {
    MicrowaveButtonType type;
    int *parameters;
} MicrowaveButton;

DefineVector(MicrowaveButton);

int ApplyButton(MicrowaveButton button, int initialValue, int maxNumber);

MicrowaveButton ParseButton(char *str);

Vector(int) CalculateAllAvailableNumbers(Vector(MicrowaveButton) microwave, Vector(int) values, int maxNumber);