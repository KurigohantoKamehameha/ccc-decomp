#include "game/math_funcs.h"

void Math_Lerp(float *out, float a, float b, float t)
{
    if (out)
        *out = a + t * (b - a);
}

float Math_DegToRad(float x0)
{
    return ((x0 * 3.1415927410125732f) / 180.0f);
}

float Math_CatmullRom(float a, float b, float c, float d, float t)
{
    float t2 = t * t;
    float a3 = 3.0f * t2;
    float d0 = c - a;
    float m0 = d0 * 0.5f;
    float t3 = t2 * t;
    float a2 = t3 * -2.0f;
    float h10 = t3 - t2 * 2.0f + t;
    float h00 = 2.0f * t3 - t2 * 3.0f + 1.0f;
    float h01 = a2 + a3;
    float d1 = d - b;
    float m1 = 0.5f * d1;
    float h11 = t3 - t2;
    return b * h00 + c * h01 + h10 * m0 + h11 * m1;
}
