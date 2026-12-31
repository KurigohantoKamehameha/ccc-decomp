#include "game/addr.h"
#include "game/key_anim_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/scale_anim_funcs.h"
#include "game/scale_keys_funcs.h"
#include "game/value_anims.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/key_anim.h"

void ScaleAnim_Init(ScaleKeyAnim *scaleKeyAnim, Addr keys, int each)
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
                scaleKeyAnim->flags |= KEY_ANIM_RANDOM;
            }
        } else if (ScaleKeys_GetRandomX((void *)keys) != 0.0f || ScaleKeys_GetRandomY((char *)keys) != 0.0f ||
                   ScaleKeys_GetRandomZ((void *)keys) != 0.0f) {
            scaleKeyAnim->scale.x = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX((void *)keys);
            scaleKeyAnim->scale.y = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomY((char *)keys);
            scaleKeyAnim->scale.z = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomZ((void *)keys);
            Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
            scaleKeyAnim->flags |= KEY_ANIM_RANDOM;
        }
    }
    if (ScaleKeys_GetScale((char *)keys) != 1.0f) {
        Vfpu_Vec3Scale(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, ScaleKeys_GetScale((char *)keys));
        scaleKeyAnim->flags |= SCALE_ANIM_SCALED;
    }
    KeyAnim_CheckKeys((KeyAnim *)scaleKeyAnim, keys, 0x14);
}

void ScaleAnim_Interpolate(
    ScaleKeyAnim *scaleKeyAnim, Vec3 *out, void *keys, unsigned char stride, void *key, float ratio)
{
    int curve = ((VecKey *)key)->curve & KEY_CURVE_SPLINE;
    if (curve == 0) {
        Vfpu_Vec3Lerp(out, &((VecKey *)key)[0].value, &((VecKey *)key)[1].value, ratio);
    } else if (curve == KEY_CURVE_SPLINE) {
        VecKey *k0, *k1, *k2, *k3;
        KeyAnim_GetSplineKeys((Addr)((void *)scaleKeyAnim), (UAddr)keys, stride, (unsigned int *)&k0,
            (unsigned int *)&k1, (unsigned int *)&k2, (unsigned int *)&k3);
        sceVfpuVector3Hermite((void *)out, &k0->value, &k1->value, &k2->value, &k3->value, ratio);
    }
}

void ScaleAnim_Update(ScaleKeyAnim *scaleKeyAnim, Addr keys)
{
    void *key = KeyAnim_Advance((KeyAnim *)scaleKeyAnim, (void *)keys, 0x14, g_ParticleStep);
    float ratio;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)scaleKeyAnim, (void *)keys, 0x14);
    if (ratio == 0.0f)
        return;
    ScaleAnim_Interpolate(scaleKeyAnim, &scaleKeyAnim->baseScale, (void *)keys, 0x14, key, ratio);
    if (scaleKeyAnim->flags & KEY_ANIM_RANDOM)
        Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
    if (scaleKeyAnim->flags & SCALE_ANIM_SCALED)
        Vfpu_Vec3Scale(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, ScaleKeys_GetScale((char *)keys));
}
