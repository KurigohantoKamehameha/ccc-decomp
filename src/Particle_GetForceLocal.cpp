#include "game/vec.h"
#include "game/particle.h"
#include "game/mat4_funcs.h"
#include "game/particle_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Particle_GetForceLocal(Particle *o, Vec3 *out, float s)
{
    float m[16];
    struct Vec3 v;
    Vfpu_QuatToMat4((Mat4 *)m, &o->quaternion);
    Mat4_TransformDir((float *)&v, (const float *)&o->force, m);
    Vfpu_Vec3Scale(out, &v, s);
}
}
