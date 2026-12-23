#include "game/vec.h"

struct O { char p[0x80]; char f80[0xF8]; struct Vec3 f178; char q[0x188 - 0x184]; float f188; };
void func_08999854(float *, void *); void sceVfpuMatrix4RotZ(float *, float *, float); void Vfpu_Mat4Mul(float *, float *, float *); void Mat4_TransformDir(struct Vec3 *, struct Vec3 *, float *); void Vfpu_Vec3Scale(struct Vec3 *, struct Vec3 *, float);
void Particle_GetForceRotated(struct O *o, struct Vec3 *out, float s){ float m[16], r[16]; struct Vec3 v; func_08999854(m, o->f80); sceVfpuMatrix4RotZ(r, r, o->f188); Vfpu_Mat4Mul(m, m, r); Mat4_TransformDir(&v, &o->f178, m); Vfpu_Vec3Scale(out, &v, s); }
