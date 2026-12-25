#include "game/key_anim_funcs.h"
#include "game/offset_anim_funcs.h"
#include "game/particle_globals.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

struct O {
    int a;
    char b0 : 2;
    char active : 1;
    char p[3];
    struct Vec3 offset;
};

void OffsetAnim_Init(void *oArg, int k)
{
    O *o = (O *)oArg;
    KeyAnim_Clear((KeyAnim *)o);
    if (k) {
        struct Vec3 *src = (struct Vec3 *)(KeyAnim_GetKey(k, 0x14, 0) + 8);
        o->offset = *src;
        if (o->offset.x != 0.0f || o->offset.y != 0.0f || o->offset.z != 0.0f)
            o->active = 1;
        KeyAnim_CheckKeys((KeyAnim *)o, k, 0x14);
    }
}

struct V {
    int pad[2];
    float v[3];
};

struct K {
    char pad[3];
    char flags;
    int pad4;
    V a;
    char padx[0x1C - 8 - sizeof(V)];
    V b;
};

struct E {
    int pad[2];
    V v;
};

void OffsetAnim_Interpolate(void *p, float *o, void *q, unsigned char m, void *c, float f)
{
    int k = ((K *)c)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp((Vec3 *)o, (Vec3 *)(&((K *)c)->a), (Vec3 *)(&((K *)c)->b), f);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)p, (unsigned int)q, m, (unsigned int *)&e0, (unsigned int *)&e1, (unsigned int *)&e2,
            (unsigned int *)&e3);
        sceVfpuVector3Hermite((void *)o, &e0->v, &e1->v, &e2->v, &e3->v, f);
    }
}

struct UpdateView {
    int a;
    char b0 : 2;
    char active : 1;
    char p[3];
    float x;
    float y;
    float z;
};

void OffsetAnim_Update(void *o, int k)
{
    char *e = (char *)KeyAnim_Advance((KeyAnim *)((UpdateView *)o), (void *)k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)((UpdateView *)o), (void *)k, 0x14);
    if (f == 0.0f)
        return;
    OffsetAnim_Interpolate((UpdateView *)o, &((UpdateView *)o)->x, (void *)k, 0x14, e, f);
    ((UpdateView *)o)->active =
        ((UpdateView *)o)->x != 0.0f || ((UpdateView *)o)->y != 0.0f || ((UpdateView *)o)->z != 0.0f;
}
