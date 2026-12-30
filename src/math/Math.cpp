#include "game/math_funcs.h"

void Math_Lerp(float *out, float from, float to, float t)
{
    if (out)
        *out = from + t * (to - from);
}

float Math_DegToRad(float degrees)
{
    return ((degrees * 3.1415927410125732f) / 180.0f);
}

float Math_CatmullRom(float before, float from, float toValue, float after, float t)
{
    float t2 = t * t;
    float t2x3 = 3.0f * t2;
    float fromSpan = toValue - before;
    float slopeOut = fromSpan * 0.5f;
    float t3 = t2 * t;
    float cubicTerm = t3 * -2.0f;
    float fromSlopeWeight = t3 - t2 * 2.0f + t;
    float fromWeight = 2.0f * t3 - t2 * 3.0f + 1.0f;
    float toWeight = cubicTerm + t2x3;
    float toSpan = after - from;
    float toSlope = 0.5f * toSpan;
    float endSlopeWeight = t3 - t2;
    return from * fromWeight + toValue * toWeight + fromSlopeWeight * slopeOut + endSlopeWeight * toSlope;
}
