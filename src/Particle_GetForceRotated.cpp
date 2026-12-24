#include "game/vec.h"
#include "game/particle.h"

extern "C" {
void Vfpu_QuatToMat4(float *, void *);
void sceVfpuMatrix4RotZ(float *, float *, float);
void Vfpu_Mat4Mul(float *, float *, float *);
void Mat4_TransformDir(struct Vec3 *, struct Vec3 *, float *);
void Vfpu_Vec3Scale(struct Vec3 *, struct Vec3 *, float);

void Particle_GetForceRotated(struct Particle *o, struct Vec3 *out, float s)
{
    float m[16], r[16];
    struct Vec3 v;
    Vfpu_QuatToMat4(m, ((char *)&o->quaternion));
    sceVfpuMatrix4RotZ(r, r, o->forceAngle);
    Vfpu_Mat4Mul(m, m, r);
    Mat4_TransformDir(&v, &o->force, m);
    Vfpu_Vec3Scale(out, &v, s);
}
}
