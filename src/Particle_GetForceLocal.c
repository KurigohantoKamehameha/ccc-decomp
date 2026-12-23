#include "game/vec.h"

struct O { char p[0x80]; char f80[0xF8]; struct Vec3 f178; };
void func_08999854(float *, void *); void Mat4_TransformDir(struct Vec3 *, struct Vec3 *, float *); void Vfpu_Vec3Scale(struct Vec3 *, struct Vec3 *, float);
void Particle_GetForceLocal(struct O *o, struct Vec3 *out, float s){ float m[16]; struct Vec3 v; func_08999854(m, o->f80); Mat4_TransformDir(&v, &o->f178, m); Vfpu_Vec3Scale(out, &v, s); }
