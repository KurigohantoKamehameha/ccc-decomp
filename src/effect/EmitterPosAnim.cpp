#include "game/effect_globals.h"
#include "game/emitter_pos_anim_funcs.h"
#include "game/key_anim.h"
#include "game/key_anim_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void EmitterPosAnim_Init(PosKeyAnim *posKeyAnim, int k)
{
    KeyAnim_Clear((KeyAnim *)posKeyAnim);
    if (k) {
        posKeyAnim->position = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x14, 0) + 8);
        KeyAnim_CheckKeys((KeyAnim *)posKeyAnim, k, 0x14);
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

void EmitterPosAnim_Interpolate(PosKeyAnim *posKeyAnim, void *o, void *q, unsigned char m, void *c, float f)
{
    int k = ((K *)c)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp((Vec3 *)o, (Vec3 *)(&((K *)c)->a), (Vec3 *)(&((K *)c)->b), f);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)posKeyAnim), (unsigned int)q, m, (unsigned int *)&e0, (unsigned int *)&e1,
            (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite(o, &e0->v, &e1->v, &e2->v, &e3->v, f);
    }
}

void EmitterPosAnim_Update(PosKeyAnim *posKeyAnim, int k)
{
    void *e = KeyAnim_Advance((KeyAnim *)posKeyAnim, (void *)k, 0x14, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)posKeyAnim, (void *)k, 0x14);
    if (f == 0.0f)
        return;
    EmitterPosAnim_Interpolate(posKeyAnim, ((char *)&posKeyAnim->position), (void *)k, 0x14, e, f);
}
