#include "game/digits_funcs.h"

extern "C" {
void Digits_Split7(int number, int *digits)
{
    int digit;
    digits[0] = (int)((float)number / 1000000.0f);
    number -= digits[0] * 1000000;
    digit = (int)((float)number / 100000.0f);
    number -= digit * 100000;
    digits[1] = digit;
    digit = (int)((float)number / 10000.0f);
    number -= digit * 10000;
    digits[2] = digit;
    digit = (int)((float)number / 1000.0f);
    number -= digit * 1000;
    digits[3] = digit;
    digit = (int)((float)number / 100.0f);
    number -= digit * 100;
    digits[4] = digit;
    digit = (int)((float)number / 10.0f);
    digits[5] = digit;
    digits[6] = number - digit * 10;
}
}
