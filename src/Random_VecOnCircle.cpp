#include "game/vec.h"

extern "C" {
float Random_Float01(void);
float Math_DegToRad(float);
float Vfpu_Cosf(float);
float Vfpu_Sinf(float);

void Random_VecOnCircle(struct Vec3 *out, float *len)
{
    float r = Math_DegToRad(Random_Float01() * 360.0f);
    out->x = Vfpu_Cosf(r) * *len;
    out->y = 0.0f;
    out->z = Vfpu_Sinf(r) * *len;
}
}
