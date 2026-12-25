#include "game/key_anim_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/scale_anim_funcs.h"
#include "game/scale_keys_funcs.h"
#include "game/value_anims.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void ScaleAnim_Init(ScaleKeyAnim *scaleKeyAnim, int e, int each)
{
    VecKey *k;
    KeyAnim_Clear((KeyAnim *)scaleKeyAnim);
    if (!e)
        return;
    k = (VecKey *)KeyAnim_GetKey(e, 0x14, 0);
    scaleKeyAnim->baseScale = k->value;
    if (each) {
        if (ScaleKeys_GetRandomY((char *)e) < 0.0f && ScaleKeys_GetRandomZ((void *)e) < 0.0f) {
            if (ScaleKeys_GetRandomX((void *)e) != 0.0f) {
                float s = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX((void *)e);
                scaleKeyAnim->scale.z = s;
                scaleKeyAnim->scale.y = s;
                scaleKeyAnim->scale.x = s;
                Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
                scaleKeyAnim->flags |= 8;
            }
        } else if (ScaleKeys_GetRandomX((void *)e) != 0.0f || ScaleKeys_GetRandomY((char *)e) != 0.0f ||
                   ScaleKeys_GetRandomZ((void *)e) != 0.0f) {
            scaleKeyAnim->scale.x = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX((void *)e);
            scaleKeyAnim->scale.y = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomY((char *)e);
            scaleKeyAnim->scale.z = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomZ((void *)e);
            Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
            scaleKeyAnim->flags |= 8;
        }
    }
    if (ScaleKeys_GetScale((char *)e) != 1.0f) {
        Vfpu_Vec3Scale(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, ScaleKeys_GetScale((char *)e));
        scaleKeyAnim->flags |= 4;
    }
    KeyAnim_CheckKeys((KeyAnim *)scaleKeyAnim, e, 0x14);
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

void ScaleAnim_Interpolate(ScaleKeyAnim *scaleKeyAnim, Vec3 *o, void *q, unsigned char m, void *c, float f)
{
    int k = ((K *)c)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp(o, (Vec3 *)(&((K *)c)->a), (Vec3 *)(&((K *)c)->b), f);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)scaleKeyAnim), (unsigned int)q, m, (unsigned int *)&e0, (unsigned int *)&e1,
            (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite((void *)o, &e0->v, &e1->v, &e2->v, &e3->v, f);
    }
}

void ScaleAnim_Update(ScaleKeyAnim *scaleKeyAnim, int k)
{
    void *e = KeyAnim_Advance((KeyAnim *)scaleKeyAnim, (void *)k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)scaleKeyAnim, (void *)k, 0x14);
    if (f == 0.0f)
        return;
    ScaleAnim_Interpolate(scaleKeyAnim, &scaleKeyAnim->baseScale, (void *)k, 0x14, e, f);
    if (scaleKeyAnim->flags & 8)
        Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
    if (scaleKeyAnim->flags & 4)
        Vfpu_Vec3Scale(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, ScaleKeys_GetScale((char *)k));
}
