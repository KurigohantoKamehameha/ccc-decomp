#include "game/actor.h"

extern "C" {
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Mat4Identity(struct Mat4 *);
void Vfpu_Mat4Mul(struct Mat4 *, struct Mat4 *, struct Mat4 *);

void Actor_GetWorldMatrix(struct Mat4 *out, Actor *actor)
{
    struct Mat4 m;
    struct Vec4 s;
    struct Mat4 r;
    float k;
    memcpy(&m, &actor->right, 0x40);
    k = actor->settings->modelScale * actor->scale.x;
    s.w = 1.0f;
    s.x = k;
    s.y = k;
    s.z = k;
    Vfpu_Mat4Identity(&r);
    r.m[0] = s.x;
    r.m[5] = s.y;
    r.m[10] = s.z;
    Vfpu_Mat4Mul(&m, &m, &r);
    *out = m;
}
}
