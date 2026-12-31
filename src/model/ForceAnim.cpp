#include "game/addr.h"
#include "game/force_anim_funcs.h"
#include "game/force_anim_globals.h"
#include "game/force_keys_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/libc_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/value_anims.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/key_anim.h"
#include "game/emitter.h"

extern "C" {
double func_089948A0(double, double);
}

void ForceAnim_Init(void *anim, void *keys)
{
    KeyAnim_Clear((KeyAnim *)((ForceKeyAnim *)anim));
    if (keys) {
        struct ForceKey *key = (ForceKey *)KeyAnim_GetKey((Addr)keys, 0x18, 0);
        float random;
        {
            unsigned char b = ForceKeys_IsAccelerating((char *)keys);
            b &= 1;
            ((ForceKeyAnim *)anim)->flags = (((ForceKeyAnim *)anim)->flags & ~FORCE_ANIM_ACCELERATES) | (b << 2);
        }
        ((ForceKeyAnim *)anim)->force = key->force;
        ((ForceKeyAnim *)anim)->strength =
            (((ForceKeyAnim *)anim)->flags & FORCE_ANIM_ACCELERATES) ? 0.0f : key->strength;
        KeyAnim_CheckKeys((KeyAnim *)((ForceKeyAnim *)anim), (Addr)keys, 0x18);
        if (ForceKeys_GetKind((char *)keys) == PARTICLE_FORCE_ROTATED) {
            ((ForceKeyAnim *)anim)->angle = Random_Float01() * D_08A1F750 * 2.0f;
        }
        ((ForceKeyAnim *)anim)->strengthScale = 1.0f;
        random = ForceKeys_GetRandom((char *)keys);
        if (random != 0.0f) {
            float k = 1.0f - Random_FloatHalf() * random;
            ((ForceKeyAnim *)anim)->flags |= KEY_ANIM_RANDOM;
            ((ForceKeyAnim *)anim)->strengthScale = k;
            ((ForceKeyAnim *)anim)->strength *= k;
        }
    } else {
        ((ForceKeyAnim *)anim)->force.x = 0.0f;
        ((ForceKeyAnim *)anim)->force.y = 0.0f;
        ((ForceKeyAnim *)anim)->force.z = 0.0f;
        ((ForceKeyAnim *)anim)->strength = 0.0f;
        ((ForceKeyAnim *)anim)->angle = 0.0f;
        ((ForceKeyAnim *)anim)->strengthScale = 1.0f;
    }
}

void ForceAnim_Interpolate(
    ForceKeyAnim *forceKeyAnim, void *out, void *keys, unsigned char stride, ForceKey *forceKey, float ratio)
{
    int curve = forceKey->curve & KEY_CURVE_SPLINE;
    if (curve == 0) {
        Vfpu_Vec3Lerp((Vec3 *)out, &forceKey[0].force, &forceKey[1].force, ratio);
    } else if (curve == KEY_CURVE_SPLINE) {
        ForceKey *k0, *k1, *k2, *k3;
        KeyAnim_GetSplineKeys((Addr)((void *)forceKeyAnim), (UAddr)keys, stride, (unsigned int *)&k0,
            (unsigned int *)&k1, (unsigned int *)&k2, (unsigned int *)&k3);
        sceVfpuVector3Hermite(out, &k0->force, &k1->force, &k2->force, &k3->force, ratio);
    }
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

void ForceAnim_Update(ForceKeyAnim *forceKeyAnim, char *keys)
{
    ForceKey *key = (ForceKey *)KeyAnim_Advance((KeyAnim *)forceKeyAnim, keys, 0x18, g_ParticleStep);
    float f;
    if (key) {
        f = KeyAnim_GetRatio((KeyAnim *)forceKeyAnim, keys, 0x18);
        if (f != 0.0f)
            ForceAnim_Interpolate(forceKeyAnim, ((char *)&forceKeyAnim->force), keys, 0x18, key, f);
        if (!(forceKeyAnim->flags & FORCE_ANIM_ACCELERATES))
            forceKeyAnim->strength = Lerp(key->strength, key[1].strength, f);
        if (ForceKeys_GetKind(keys) == PARTICLE_FORCE_ROTATED && KeyAnim_IsNewKey((KeyAnim *)forceKeyAnim))
            forceKeyAnim->angle = Random_FloatHalf() * D_08A1F750 * 2.0f;
    }
    if (forceKeyAnim->flags & FORCE_ANIM_ACCELERATES) {
        f = forceKeyAnim->time - g_ParticleStep;
        if (f != forceKeyAnim->time) {
            if (!key)
                key = (ForceKey *)KeyAnim_GetKey((Addr)keys, 0x18, forceKeyAnim->key);
            if (key[1].frame < KEY_FRAME_END) {
                float g = KeyAnim_GetRatio((KeyAnim *)forceKeyAnim, keys, 0x18);
                float v = Lerp(key->strength, key[1].strength, g);
                forceKeyAnim->strength = func_089948A0(forceKeyAnim->strength, v * fabs(forceKeyAnim->time - f));
                if (!(forceKeyAnim->strength <= key[1].strength))
                    forceKeyAnim->strength = key[1].strength;
            } else {
                forceKeyAnim->strength =
                    func_089948A0(forceKeyAnim->strength, key->strength * fabs(forceKeyAnim->time - f));
            }
        }
    }
}
