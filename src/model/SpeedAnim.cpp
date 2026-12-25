#include "game/key_anim_funcs.h"
#include "game/math_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/speed_anim_funcs.h"
#include "game/speed_keys_funcs.h"
#include "game/value_anims.h"

void SpeedAnim_Init(SpeedKeyAnim *speedKeyAnim, int keys)
{
    KeyAnim_Clear((KeyAnim *)speedKeyAnim);
    if (keys) {
        struct FloatKey *key = (FloatKey *)KeyAnim_GetKey(keys, 0xC, 0);
        float f = Random_FloatHalf();
        float scale = 1.0f - f * SpeedKeys_GetRandom((char *)keys);
        speedKeyAnim->speed = scale;
        speedKeyAnim->baseSpeed = key->value * scale;
        KeyAnim_CheckKeys((KeyAnim *)speedKeyAnim, keys, 0xC);
    }
}

struct K {
    char pad[3];
    char flags;
    int pad4;
    float a;
    char pad0C[8];
    float b;
};

struct E {
    int pad[2];
    float v;
};

void SpeedAnim_Interpolate(
    SpeedKeyAnim *speedKeyAnim, float *out, void *keys, unsigned char stride, void *key, float ratio)
{
    int k = ((K *)key)->flags & 0x10;
    if (k == 0) {
        float a = ((K *)key)->a;
        *out = (((K *)key)->b - a) * ratio + a;
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)speedKeyAnim), (unsigned int)keys, stride, (unsigned int *)&e0,
            (unsigned int *)&e1, (unsigned int *)&e2, (unsigned int *)&e3);
        *out = Math_CatmullRom(e0->v, e1->v, e2->v, e3->v, ratio);
    }
}

void SpeedAnim_Update(SpeedKeyAnim *speedKeyAnim, int keys)
{
    void *key = KeyAnim_Advance((KeyAnim *)speedKeyAnim, (void *)keys, 0xC, g_ParticleStep);
    float ratio;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)speedKeyAnim, (void *)keys, 0xC);
    if (ratio == 0.0f)
        return;
    SpeedAnim_Interpolate(speedKeyAnim, &speedKeyAnim->baseSpeed, (void *)keys, 0xC, key, ratio);
    speedKeyAnim->baseSpeed *= speedKeyAnim->speed;
}
