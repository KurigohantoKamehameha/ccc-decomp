#include "game/addr.h"
#include "game/effect_globals.h"
#include "game/emitter_dir_anim_funcs.h"
#include "game/key_anim.h"
#include "game/key_anim_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

struct P {
    int a, b;
    struct Vec3 direction;
    float spreadAngle;
    float spreadRandom;
};

void EmitterDirAnim_Init(DirKeyAnim *dirKeyAnim, int keys)
{
    KeyAnim_Clear((KeyAnim *)dirKeyAnim);
    if (keys) {
        struct P *key = (P *)KeyAnim_GetKey(keys, 0x1C, 0);
        dirKeyAnim->direction = key->direction;
        dirKeyAnim->spreadAngle = key->spreadAngle;
        dirKeyAnim->spreadRandom = key->spreadRandom;
        KeyAnim_CheckKeys((KeyAnim *)dirKeyAnim, keys, 0x1C);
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
    char padx[0x24 - 8 - sizeof(V)];
    V b;
};

struct E {
    int pad[2];
    V v;
};

void EmitterDirAnim_Interpolate(void *anim, void *out, void *keys, unsigned char stride, void *current, float ratio)
{
    int isSpline = ((K *)current)->flags & KEY_CURVE_SPLINE;
    if (isSpline == 0) {
        Vfpu_Vec3Lerp((Vec3 *)out, (Vec3 *)(&((K *)current)->a), (Vec3 *)(&((K *)current)->b), ratio);
    } else if (isSpline == KEY_CURVE_SPLINE) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((Addr)anim, (UAddr)keys, stride, (unsigned int *)&e0, (unsigned int *)&e1,
            (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite(out, &e0->v, &e1->v, &e2->v, &e3->v, ratio);
    }
}

struct O {
    int a, b;
    struct Vec3 direction;
    struct Vec3 spread;
};

void EmitterDirAnim_Update(void *anim, Addr keys)
{
    char *current = (char *)KeyAnim_Advance((KeyAnim *)((O *)anim), (void *)keys, 0x1C, g_EffectStep);
    float ratio;
    if (!current)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)((O *)anim), (void *)keys, 0x1C);
    if (ratio == 0.0f)
        return;
    EmitterDirAnim_Interpolate((O *)anim, &((O *)anim)->direction, (void *)keys, 0x1C, current, ratio);
    Vfpu_Vec2Lerp(&((O *)anim)->spread, current + 0x14, current + 0x30, ratio);
}
