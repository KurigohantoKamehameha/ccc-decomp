#include "game/vec.h"

extern "C" {
void Vfpu_Vec4Normalize(struct Vec4 *, struct Vec4 *);
void Vfpu_QuatFromAxisAngle(struct Vec4 *, struct Vec4 *, float);
void Vfpu_QuatToMat4(struct Mat4 *, struct Vec4 *);

struct Mat4 *Mat4_FromAxisAngle(struct Mat4 *out, int unused, struct Vec4 *q, float a)
{
    struct Vec4 t = *q;
    struct Vec4 u, w;
    struct Mat4 m;
    Vfpu_Vec4Normalize(&u, &t);
    Vfpu_QuatFromAxisAngle(&w, &u, a);
    Vfpu_QuatToMat4(&m, &w);
    *out = m;
    return out;
}
}
