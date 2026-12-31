#include "game/addr.h"
#include "game/effect_globals.h"
#include "game/emitter_rate_anim_funcs.h"
#include "game/key_anim.h"
#include "game/key_anim_funcs.h"

struct S1;

struct S1 {
    char pad0[0x8];
    unsigned short count;
    char padA[0x2];
    float interval;
};

void EmitterRateAnim_Init(RateKeyAnim *rateKeyAnim, int keys)
{
    KeyAnim_Clear((KeyAnim *)rateKeyAnim);
    if (keys == 0) {
        return;
    }
    S1 *key = (S1 *)KeyAnim_GetKey(keys, 0x10, 0);
    rateKeyAnim->count = key->count;
    rateKeyAnim->interval = key->interval;
    KeyAnim_CheckKeys((KeyAnim *)rateKeyAnim, keys, 0x10);
}

struct E {
    char p[8];
    unsigned short count;
    char q[2];
    float interval;
    char r[8];
    unsigned short nextCount;
    char s[2];
    float nextInterval;
};

void EmitterRateAnim_Update(RateKeyAnim *rateKeyAnim, Addr keys)
{
    struct E *current = (E *)KeyAnim_Advance((KeyAnim *)rateKeyAnim, (void *)keys, 0x10, g_EffectStep);
    float ratio;
    if (!current)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)rateKeyAnim, (void *)keys, 0x10);
    if (ratio == 0.0f)
        return;
    {
        float lo = current->count;
        rateKeyAnim->count = (short)(((float)current->nextCount - lo) * ratio + lo);
    }
    {
        float lo2 = current->interval;
        rateKeyAnim->interval = (current->nextInterval - lo2) * ratio + lo2;
    }
}
