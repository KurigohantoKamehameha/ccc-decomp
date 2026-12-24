extern "C" {
#include "game/types.h"

typedef struct P {
    char pad[0x430];
    Mat4 m;
} P;

void BattleUnit_GetForward(P **pp, Vec3 *out)
{
    Mat4 m = (*pp)->m;
    float x = m.m[8], y = m.m[9], z = m.m[10];
    out->x = x;
    out->y = y;
    out->z = z;
}
}
