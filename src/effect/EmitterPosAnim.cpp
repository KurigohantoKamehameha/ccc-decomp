#include "game/addr.h"
#include "game/effect_globals.h"
#include "game/emitter_pos_anim_funcs.h"
#include "game/key_anim.h"
#include "game/key_anim_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void EmitterPosAnim_Init(PosKeyAnim *posKeyAnim, int keys)
{
    KeyAnim_Clear((KeyAnim *)posKeyAnim);
    if (keys) {
        posKeyAnim->position = *(struct Vec3 *)(KeyAnim_GetKey(keys, 0x14, 0) + 8);
        KeyAnim_CheckKeys((KeyAnim *)posKeyAnim, keys, 0x14);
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

void EmitterPosAnim_Interpolate(
    PosKeyAnim *posKeyAnim, void *out, void *keys, unsigned char stride, void *current, float ratio)
{
    int isSpline = ((K *)current)->flags & KEY_CURVE_SPLINE;
    if (isSpline == 0) {
        Vfpu_Vec3Lerp((Vec3 *)out, (Vec3 *)(&((K *)current)->a), (Vec3 *)(&((K *)current)->b), ratio);
    } else if (isSpline == KEY_CURVE_SPLINE) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((Addr)((void *)posKeyAnim), (UAddr)keys, stride, (unsigned int *)&e0, (unsigned int *)&e1,
            (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite(out, &e0->v, &e1->v, &e2->v, &e3->v, ratio);
    }
}

void EmitterPosAnim_Update(PosKeyAnim *posKeyAnim, Addr keys)
{
    void *current = KeyAnim_Advance((KeyAnim *)posKeyAnim, (void *)keys, 0x14, g_EffectStep);
    float ratio;
    if (!current)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)posKeyAnim, (void *)keys, 0x14);
    if (ratio == 0.0f)
        return;
    EmitterPosAnim_Interpolate(posKeyAnim, ((char *)&posKeyAnim->position), (void *)keys, 0x14, current, ratio);
}
