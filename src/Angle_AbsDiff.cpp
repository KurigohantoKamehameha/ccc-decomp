#include "game/angle_funcs.h"

extern "C" float __builtin_allegrex_abs_s(float);

float Angle_AbsDiff(float a, float b)
{
    return __builtin_allegrex_abs_s(Angle_Diff(a, b));
}
