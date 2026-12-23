#include "game/vec.h"
#include "game/particle.h"
void func_08999854(float *, void *); void Mat4_TransformDir(struct Vec3 *, struct Vec3 *, float *); void Vfpu_Vec3Scale(struct Vec3 *, struct Vec3 *, float);
void Particle_GetForceLocal(struct Particle *o, struct Vec3 *out, float s){ float m[16]; struct Vec3 v; func_08999854(m, ((char *)&o->quaternion)); Mat4_TransformDir(&v, &o->force, m); Vfpu_Vec3Scale(out, &v, s); }
