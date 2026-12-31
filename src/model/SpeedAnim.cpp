#include "game/addr.h"
#include "game/key_anim_funcs.h"
#include "game/math_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/speed_anim_funcs.h"
#include "game/speed_keys_funcs.h"
#include "game/value_anims.h"
#include "game/key_anim.h"

void SpeedAnim_Init(SpeedKeyAnim *speedKeyAnim, Addr keys)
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

void SpeedAnim_Interpolate(
    SpeedKeyAnim *speedKeyAnim, float *out, void *keys, unsigned char stride, void *key, float ratio)
{
    int curve = ((FloatKey *)key)->curve & KEY_CURVE_SPLINE;
    if (curve == 0) {
        float a = ((FloatKey *)key)[0].value;
        *out = (((FloatKey *)key)[1].value - a) * ratio + a;
    } else if (curve == KEY_CURVE_SPLINE) {
        FloatKey *k0, *k1, *k2, *k3;
        KeyAnim_GetSplineKeys((Addr)((void *)speedKeyAnim), (UAddr)keys, stride, (unsigned int *)&k0,
            (unsigned int *)&k1, (unsigned int *)&k2, (unsigned int *)&k3);
        *out = Math_CatmullRom(k0->value, k1->value, k2->value, k3->value, ratio);
    }
}

void SpeedAnim_Update(SpeedKeyAnim *speedKeyAnim, Addr keys)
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
