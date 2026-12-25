#include "game/key_anim_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/scale_anim_funcs.h"
#include "game/scale_keys_funcs.h"
#include "game/value_anims.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void ScaleAnim_Init(ScaleKeyAnim *scaleKeyAnim, int keys, int each)
{
    VecKey *firstKey;
    KeyAnim_Clear((KeyAnim *)scaleKeyAnim);
    if (!keys)
        return;
    firstKey = (VecKey *)KeyAnim_GetKey(keys, 0x14, 0);
    scaleKeyAnim->baseScale = firstKey->value;
    if (each) {
        if (ScaleKeys_GetRandomY((char *)keys) < 0.0f && ScaleKeys_GetRandomZ((void *)keys) < 0.0f) {
            if (ScaleKeys_GetRandomX((void *)keys) != 0.0f) {
                float s = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX((void *)keys);
                scaleKeyAnim->scale.z = s;
                scaleKeyAnim->scale.y = s;
                scaleKeyAnim->scale.x = s;
                Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
                scaleKeyAnim->flags |= 8;
            }
        } else if (ScaleKeys_GetRandomX((void *)keys) != 0.0f || ScaleKeys_GetRandomY((char *)keys) != 0.0f ||
                   ScaleKeys_GetRandomZ((void *)keys) != 0.0f) {
            scaleKeyAnim->scale.x = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX((void *)keys);
            scaleKeyAnim->scale.y = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomY((char *)keys);
            scaleKeyAnim->scale.z = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomZ((void *)keys);
            Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
            scaleKeyAnim->flags |= 8;
        }
    }
    if (ScaleKeys_GetScale((char *)keys) != 1.0f) {
        Vfpu_Vec3Scale(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, ScaleKeys_GetScale((char *)keys));
        scaleKeyAnim->flags |= 4;
    }
    KeyAnim_CheckKeys((KeyAnim *)scaleKeyAnim, keys, 0x14);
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

void ScaleAnim_Interpolate(
    ScaleKeyAnim *scaleKeyAnim, Vec3 *out, void *keys, unsigned char stride, void *key, float ratio)
{
    int k = ((K *)key)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp(out, (Vec3 *)(&((K *)key)->a), (Vec3 *)(&((K *)key)->b), ratio);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)scaleKeyAnim), (unsigned int)keys, stride, (unsigned int *)&e0,
            (unsigned int *)&e1, (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite((void *)out, &e0->v, &e1->v, &e2->v, &e3->v, ratio);
    }
}

void ScaleAnim_Update(ScaleKeyAnim *scaleKeyAnim, int keys)
{
    void *key = KeyAnim_Advance((KeyAnim *)scaleKeyAnim, (void *)keys, 0x14, g_ParticleStep);
    float ratio;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)scaleKeyAnim, (void *)keys, 0x14);
    if (ratio == 0.0f)
        return;
    ScaleAnim_Interpolate(scaleKeyAnim, &scaleKeyAnim->baseScale, (void *)keys, 0x14, key, ratio);
    if (scaleKeyAnim->flags & 8)
        Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
    if (scaleKeyAnim->flags & 4)
        Vfpu_Vec3Scale(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, ScaleKeys_GetScale((char *)keys));
}
