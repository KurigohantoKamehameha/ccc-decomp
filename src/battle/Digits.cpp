#include "game/digits_funcs.h"

void Digits_Split4(int n, int *out)
{
    int digit;
    out[0] = (int)((float)n / 1000.0f);
    n -= out[0] * 1000;
    digit = (int)((float)n / 100.0f);
    n -= digit * 100;
    out[1] = digit;
    digit = (int)((float)n / 10.0f);
    out[2] = digit;
    out[3] = n - digit * 10;
}

void Digits_Split5(int number, int *digits)
{
    int digit;
    digits[0] = (int)((float)number / 10000.0f);
    number -= digits[0] * 10000;
    digit = (int)((float)number / 1000.0f);
    number -= digit * 1000;
    digits[1] = digit;
    digit = (int)((float)number / 100.0f);
    number -= digit * 100;
    digits[2] = digit;
    digit = (int)((float)number / 10.0f);
    digits[3] = digit;
    digits[4] = number - digit * 10;
}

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
