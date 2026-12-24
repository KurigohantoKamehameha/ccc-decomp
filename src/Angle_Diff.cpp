#include "game/angle_funcs.h"
#include "game/angle_globals.h"

extern "C" float __builtin_allegrex_abs_s(float);

float Angle_Diff(float a0, float a1)
{
    float d = (a0 + D_08A29A58) - (a1 + D_08A29A58);
    float d2 = d + 360.0f;
    float d3 = d - 360.0f;
    float a = __builtin_allegrex_abs_s(d);
    float b = __builtin_allegrex_abs_s(d2);
    float c = __builtin_allegrex_abs_s(d3);
    if (a < b && a < c)
        return d;
    if (b < c)
        return d2;
    return d3;
}
