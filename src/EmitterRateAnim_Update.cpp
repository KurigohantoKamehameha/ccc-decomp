#include "game/key_anim.h"

extern "C" {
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

extern float g_EffectStep;
struct E *KeyAnim_Advance(struct RateKeyAnim *, int, int, float);
float KeyAnim_GetRatio(struct RateKeyAnim *, int, int);

void EmitterRateAnim_Update(RateKeyAnim *rateKeyAnim, int k)
{
    struct E *e = KeyAnim_Advance(rateKeyAnim, k, 0x10, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio(rateKeyAnim, k, 0x10);
    if (f == 0.0f)
        return;
    {
        float lo = e->count;
        rateKeyAnim->count = (short)(((float)e->nextCount - lo) * f + lo);
    }
    {
        float lo2 = e->interval;
        rateKeyAnim->interval = (e->nextInterval - lo2) * f + lo2;
    }
}
}
