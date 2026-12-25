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

void OffsetAnim_Init(void *anim, int keys)
{
    O *o = (O *)anim;
    KeyAnim_Clear((KeyAnim *)o);
    if (keys) {
        struct Vec3 *src = (struct Vec3 *)(KeyAnim_GetKey(keys, 0x14, 0) + 8);
        o->offset = *src;
        if (o->offset.x != 0.0f || o->offset.y != 0.0f || o->offset.z != 0.0f)
            o->active = 1;
        KeyAnim_CheckKeys((KeyAnim *)o, keys, 0x14);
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

void OffsetAnim_Interpolate(void *anim, float *out, void *keys, unsigned char stride, void *key, float ratio)
{
    int k = ((K *)key)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp((Vec3 *)out, (Vec3 *)(&((K *)key)->a), (Vec3 *)(&((K *)key)->b), ratio);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)anim, (unsigned int)keys, stride, (unsigned int *)&e0, (unsigned int *)&e1,
            (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite((void *)out, &e0->v, &e1->v, &e2->v, &e3->v, ratio);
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

void OffsetAnim_Update(void *anim, int keys)
{
    char *key = (char *)KeyAnim_Advance((KeyAnim *)((UpdateView *)anim), (void *)keys, 0x14, g_ParticleStep);
    float ratio;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)((UpdateView *)anim), (void *)keys, 0x14);
    if (ratio == 0.0f)
        return;
    OffsetAnim_Interpolate((UpdateView *)anim, &((UpdateView *)anim)->x, (void *)keys, 0x14, key, ratio);
    ((UpdateView *)anim)->active =
        ((UpdateView *)anim)->x != 0.0f || ((UpdateView *)anim)->y != 0.0f || ((UpdateView *)anim)->z != 0.0f;
}
