#include "game/random_funcs.h"
#include "game/vfpu_funcs.h"

void Random_VecInBox(void *p0, Vec3 *p1)
{
    Random_VecHalf(p0);
    Vfpu_Vec3Mul((Vec3 *)p0, (const Vec3 *)p0, p1);
}
