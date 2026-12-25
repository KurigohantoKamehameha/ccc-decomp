#include "game/particle_funcs.h"

extern "C" int Vfpu_Vec3Scale(int, int, int);

void Particle_GetForceWorld(int particle, Vec3 *out, float scale)
{
    Vfpu_Vec3Scale((int)out, (particle + 376), (particle + 376));
}
