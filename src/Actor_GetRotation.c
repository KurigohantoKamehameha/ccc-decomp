#include "game/vec.h"

typedef struct A { char p[0x200]; float px; float py; float pz; char p20C[0xA30 - 0x20C]; Vec3 rot; } A;
extern float sceVfpuScalarAtan2(float, float);

Vec3 *Actor_GetRotation(A *a)
{
    if (a->rot.x == 0.0f && a->rot.z == 0.0f) a->rot.y = sceVfpuScalarAtan2(a->px, a->pz);
    return &a->rot;
}
