#include "game/digits_funcs.h"

extern "C" {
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
}
