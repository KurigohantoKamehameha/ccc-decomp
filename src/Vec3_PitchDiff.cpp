#include "game/vec3_funcs.h"

extern "C" float Angle_AbsDiffRad(float, float);

float Vec3_PitchDiff(Vec3WA *a, Vec3WA *b)
{
    float x = Vec3_GetPitch((Vec3 *)a);
    return Angle_AbsDiffRad(x, Vec3_GetPitch((Vec3 *)b));
}
