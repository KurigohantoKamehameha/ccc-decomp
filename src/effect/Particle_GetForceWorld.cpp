#include "game/particle_funcs.h"

extern "C" int Vfpu_Vec3Scale(int, int, int);

void Particle_GetForceWorld(int p0, Vec3 *p1, float arg2)
{
    Vfpu_Vec3Scale((int)p1, (p0 + 376), (p0 + 376));
}
