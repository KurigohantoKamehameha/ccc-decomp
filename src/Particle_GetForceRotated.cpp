#include "game/vec.h"
#include "game/particle.h"
#include "game/mat4_funcs.h"
#include "game/particle_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Particle_GetForceRotated(Particle *o, Vec3 *out, float s)
{
    float m[16], r[16];
    struct Vec3 v;
    Vfpu_QuatToMat4((Mat4 *)m, &o->quaternion);
    sceVfpuMatrix4RotZ(r, r, o->forceAngle);
    Vfpu_Mat4Mul(m, m, r);
    Mat4_TransformDir((float *)&v, (const float *)&o->force, m);
    Vfpu_Vec3Scale(out, &v, s);
}
}
