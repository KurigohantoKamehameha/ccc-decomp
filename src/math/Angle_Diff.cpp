#include "game/angle_funcs.h"
#include "game/angle_globals.h"

extern "C" float __builtin_allegrex_abs_s(float);

float Angle_Diff(float to, float from)
{
    float diff = (to + AngleHalfCircle) - (from + AngleHalfCircle);
    float diffAbove = diff + 360.0f;
    float diffBelow = diff - 360.0f;
    float size = __builtin_allegrex_abs_s(diff);
    float sizeAbove = __builtin_allegrex_abs_s(diffAbove);
    float sizeBelow = __builtin_allegrex_abs_s(diffBelow);
    if (size < sizeAbove && size < sizeBelow)
        return diff;
    if (sizeAbove < sizeBelow)
        return diffAbove;
    return diffBelow;
}
