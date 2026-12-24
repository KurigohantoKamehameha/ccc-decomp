#include "game/random_funcs.h"
#include "game/vfpu_funcs.h"

void Random_VecOnSphere(Mat4A *p0, float x0)
{
    Random_VecHalf(p0);
    Vfpu_Vec3Normalize(p0, p0);
    Vfpu_Vec3Scale(p0, p0, x0);
}
