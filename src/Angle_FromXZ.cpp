#include "game/angle_funcs.h"

extern "C" float func_089896DC(float, float);

float Angle_FromXZ(float a, float b, float c)
{
    return Angle_ToDeg(func_089896DC(a, c));
}
