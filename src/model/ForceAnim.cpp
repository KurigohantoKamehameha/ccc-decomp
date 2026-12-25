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

extern "C" {
double func_089948A0(double, double);
}

struct Obj {
    int time;
    signed char flags;
    char pad[3];
    struct Vec3 force;
    float strength;
    float angle;
    float strengthScale;
};

void ForceAnim_Init(void *anim, void *keys)
{
    KeyAnim_Clear((KeyAnim *)((Obj *)anim));
    if (keys) {
        struct ForceKey *key = (ForceKey *)KeyAnim_GetKey((int)keys, 0x18, 0);
        float random;
        {
            unsigned char b = ForceKeys_IsAccelerating((char *)keys);
            b &= 1;
            ((Obj *)anim)->flags = (((Obj *)anim)->flags & ~4) | (b << 2);
        }
        ((Obj *)anim)->force = key->force;
        ((Obj *)anim)->strength = (((Obj *)anim)->flags & 4) ? 0.0f : key->strength;
        KeyAnim_CheckKeys((KeyAnim *)((Obj *)anim), (int)keys, 0x18);
        if (ForceKeys_GetKind((char *)keys) == 2) {
            ((Obj *)anim)->angle = Random_Float01() * D_08A1F750 * 2.0f;
        }
        ((Obj *)anim)->strengthScale = 1.0f;
        random = ForceKeys_GetRandom((char *)keys);
        if (random != 0.0f) {
            float k = 1.0f - Random_FloatHalf() * random;
            ((Obj *)anim)->flags |= 8;
            ((Obj *)anim)->strengthScale = k;
            ((Obj *)anim)->strength *= k;
        }
    } else {
        ((Obj *)anim)->force.x = 0.0f;
        ((Obj *)anim)->force.y = 0.0f;
        ((Obj *)anim)->force.z = 0.0f;
        ((Obj *)anim)->strength = 0.0f;
        ((Obj *)anim)->angle = 0.0f;
        ((Obj *)anim)->strengthScale = 1.0f;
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
    char padx[0x20 - 8 - sizeof(V)];
    V b;
};

struct E {
    int pad[2];
    V v;
};

void ForceAnim_Interpolate(
    ForceKeyAnim *forceKeyAnim, void *out, void *keys, unsigned char stride, ForceKey *forceKey, float ratio)
{
    int k = ((K *)forceKey)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp((Vec3 *)out, (Vec3 *)(&((K *)forceKey)->a), (Vec3 *)(&((K *)forceKey)->b), ratio);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)forceKeyAnim), (unsigned int)keys, stride, (unsigned int *)&e0,
            (unsigned int *)&e1, (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite(out, &e0->v, &e1->v, &e2->v, &e3->v, ratio);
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
        if (!(forceKeyAnim->flags & 4))
            forceKeyAnim->strength = Lerp(key->strength, key[1].strength, f);
        if (ForceKeys_GetKind(keys) == 2 && KeyAnim_IsFlag2((KeyAnim *)forceKeyAnim))
            forceKeyAnim->angle = Random_FloatHalf() * D_08A1F750 * 2.0f;
    }
    if (forceKeyAnim->flags & 4) {
        f = forceKeyAnim->time - g_ParticleStep;
        if (f != forceKeyAnim->time) {
            if (!key)
                key = (ForceKey *)KeyAnim_GetKey((int)keys, 0x18, forceKeyAnim->key);
            if (key[1].frame < 0x4000) {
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
