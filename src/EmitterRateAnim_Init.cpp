#include "game/key_anim.h"

struct S1;

struct S1 {
    char pad0[0x8];
    unsigned short count;
    char padA[0x2];
    float interval;
};

extern "C" int KeyAnim_Clear(RateKeyAnim *);
extern "C" S1 *KeyAnim_GetKey(int, int, int);
extern "C" int KeyAnim_CheckKeys(RateKeyAnim *, int, int, float);

extern "C" void EmitterRateAnim_Init(RateKeyAnim *rateKeyAnim, int p1)
{
    KeyAnim_Clear(rateKeyAnim);
    if (p1 == 0) {
        return;
    }
    S1 *r1 = KeyAnim_GetKey(p1, 0x10, 0);
    rateKeyAnim->count = r1->count;
    rateKeyAnim->interval = r1->interval;
    KeyAnim_CheckKeys(rateKeyAnim, p1, 0x10, r1->interval);
    return;
}
