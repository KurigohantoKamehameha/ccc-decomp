#include "game/math_funcs.h"

void Math_Lerp(float *out, float a, float b, float t)
{
    if (out)
        *out = a + t * (b - a);
}
