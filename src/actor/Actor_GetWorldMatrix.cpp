#include "game/actor.h"
#include "game/libc_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Actor_GetWorldMatrix(Mat4 *out, Actor *actor)
{
    struct Mat4 matrix;
    struct Vec4 s;
    struct Mat4 r;
    float k;
    memcpy(&matrix, &actor->right, 0x40);
    k = actor->settings->modelScale * actor->scale.x;
    s.w = 1.0f;
    s.x = k;
    s.y = k;
    s.z = k;
    Vfpu_Mat4Identity(&r);
    r.m[0] = s.x;
    r.m[5] = s.y;
    r.m[10] = s.z;
    Vfpu_Mat4Mul(&matrix, &matrix, &r);
    *out = matrix;
}
}
