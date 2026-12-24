#include "game/value_anims.h"
#include "game/force_anim_funcs.h"
#include "game/force_keys_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/libc_funcs.h"
#include "game/random_funcs.h"
#include "game/force_anim_globals.h"
#include "game/particle_globals.h"

extern "C" {
double func_089948A0(double, double);

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

void ForceAnim_Update(ForceKeyAnim *forceKeyAnim, char *t)
{
    ForceKey *k = (ForceKey *)KeyAnim_Advance((KeyAnim *)forceKeyAnim, t, 0x18, g_ParticleStep);
    float f;
    if (k) {
        f = KeyAnim_GetRatio((KeyAnim *)forceKeyAnim, t, 0x18);
        if (f != 0.0f)
            ForceAnim_Interpolate(forceKeyAnim, ((char *)&forceKeyAnim->force), t, 0x18, k, f);
        if (!(forceKeyAnim->flags & 4))
            forceKeyAnim->strength = Lerp(k->strength, k[1].strength, f);
        if (ForceKeys_GetKind(t) == 2 && KeyAnim_IsFlag2((KeyAnim *)forceKeyAnim))
            forceKeyAnim->angle = Random_FloatHalf() * D_08A1F750 * 2.0f;
    }
    if (forceKeyAnim->flags & 4) {
        f = forceKeyAnim->time - g_ParticleStep;
        if (f != forceKeyAnim->time) {
            if (!k)
                k = (ForceKey *)KeyAnim_GetKey((int)t, 0x18, forceKeyAnim->key);
            if (k[1].frame < 0x4000) {
                float g = KeyAnim_GetRatio((KeyAnim *)forceKeyAnim, t, 0x18);
                float v = Lerp(k->strength, k[1].strength, g);
                forceKeyAnim->strength = func_089948A0(forceKeyAnim->strength, v * fabs(forceKeyAnim->time - f));
                if (!(forceKeyAnim->strength <= k[1].strength))
                    forceKeyAnim->strength = k[1].strength;
            } else {
                forceKeyAnim->strength = func_089948A0(forceKeyAnim->strength, k->strength * fabs(forceKeyAnim->time - f));
            }
        }
    }
}
}
