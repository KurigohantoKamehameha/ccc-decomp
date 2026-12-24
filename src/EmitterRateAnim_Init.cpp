#include "game/key_anim.h"
#include "game/emitter_rate_anim_funcs.h"
#include "game/key_anim_funcs.h"

struct S1;

struct S1 {
    char pad0[0x8];
    unsigned short count;
    char padA[0x2];
    float interval;
};

void EmitterRateAnim_Init(RateKeyAnim *rateKeyAnim, int p1)
{
    KeyAnim_Clear((KeyAnim *)rateKeyAnim);
    if (p1 == 0) {
        return;
    }
    S1 *r1 = (S1 *)KeyAnim_GetKey(p1, 0x10, 0);
    rateKeyAnim->count = r1->count;
    rateKeyAnim->interval = r1->interval;
    KeyAnim_CheckKeys((KeyAnim *)rateKeyAnim, p1, 0x10);
    return;
}
