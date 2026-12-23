#include "game/vec.h"

float Random_Float01(void); float Math_DegToRad(float); float func_08999448(float); float func_08999470(float);
void Random_VecOnCircle(struct Vec3 *out, float *len){ float r = Math_DegToRad(Random_Float01() * 360.0f); out->x = func_08999448(r) * *len; out->y = 0.0f; out->z = func_08999470(r) * *len; }
