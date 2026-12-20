#include "game/funcs.h"
#include "game/protos.h"
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct A { char p[0x410]; Vec3 r0; char p41C[0xA30 - 0x41C]; Vec3 rot; } A;
void Actor_SetRotationVec(A *a, Vec3 *v)
{
    Vec3 *r;
    a->rot.x = v->x;
    a->rot.y = v->y;
    a->rot.z = v->z;
    r = &a->rot;
    a->r0.x = r->x;
    a->r0.y = r->y;
    a->r0.z = r->z;
    Actor_SetRotY(a, v->y);
}
