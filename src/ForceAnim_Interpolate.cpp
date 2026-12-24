#include "game/force_anim_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/vfpu_funcs.h"

struct V {
    int pad[2];
    float v[3];
};

struct K {
    char pad[3];
    char flags;
    int pad4;
    V a;
    char padx[0x20 - 8 - sizeof(V)];
    V b;
};

struct E {
    int pad[2];
    V v;
};

void ForceAnim_Interpolate(ForceKeyAnim *forceKeyAnim, void *o, void *q, unsigned char m, ForceKey *forceKey, float f)
{
    int k = ((K *)forceKey)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp((Vec3 *)o, (Vec3 *)(&((K *)forceKey)->a), (Vec3 *)(&((K *)forceKey)->b), f);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)forceKeyAnim), (unsigned int)q, m, (unsigned int *)&e0, (unsigned int *)&e1, (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite(o, &e0->v, &e1->v, &e2->v, &e3->v, f);
    }
}
