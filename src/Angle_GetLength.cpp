#include "game/angle_funcs.h"

extern "C" float sqrtf(float);

float Angle_GetLength(float x, float y, float z)
{
    return sqrtf(x * x + y * y + z * z);
}
