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

void EmitterDirAnim_Init(DirKeyAnim *dirKeyAnim, int k)
{
    KeyAnim_Clear((KeyAnim *)dirKeyAnim);
    if (k) {
        struct P *p = (P *)KeyAnim_GetKey(k, 0x1C, 0);
        dirKeyAnim->direction = p->direction;
        dirKeyAnim->spreadAngle = p->spreadAngle;
        dirKeyAnim->spreadRandom = p->spreadRandom;
        KeyAnim_CheckKeys((KeyAnim *)dirKeyAnim, k, 0x1C);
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

void EmitterDirAnim_Interpolate(void *p, void *o, void *q, unsigned char m, void *c, float f)
{
    int k = ((K *)c)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp((Vec3 *)o, (Vec3 *)(&((K *)c)->a), (Vec3 *)(&((K *)c)->b), f);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)p, (unsigned int)q, m, (unsigned int *)&e0, (unsigned int *)&e1, (unsigned int *)&e2,
            (unsigned int *)&e3);
        sceVfpuVector3Hermite(o, &e0->v, &e1->v, &e2->v, &e3->v, f);
    }
}

struct O {
    int a, b;
    struct Vec3 direction;
    struct Vec3 spread;
};

void EmitterDirAnim_Update(void *o, int k)
{
    char *e = (char *)KeyAnim_Advance((KeyAnim *)((O *)o), (void *)k, 0x1C, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)((O *)o), (void *)k, 0x1C);
    if (f == 0.0f)
        return;
    EmitterDirAnim_Interpolate((O *)o, &((O *)o)->direction, (void *)k, 0x1C, e, f);
    Vfpu_Vec2Lerp(&((O *)o)->spread, e + 0x14, e + 0x30, f);
}
