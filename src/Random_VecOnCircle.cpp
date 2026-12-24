#include "game/vec.h"
#include "game/math_funcs.h"
#include "game/random_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Random_VecOnCircle(Vec3 *out, float *len)
{
    float r = Math_DegToRad(Random_Float01() * 360.0f);
    out->x = Vfpu_Cosf(r) * *len;
    out->y = 0.0f;
    out->z = Vfpu_Sinf(r) * *len;
}
}
