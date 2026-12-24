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

extern "C" void EmitterRateAnim_Init(RateKeyAnim *p0, int p1)
{
    KeyAnim_Clear(p0);
    if (p1 == 0) {
        return;
    }
    S1 *r1 = KeyAnim_GetKey(p1, 0x10, 0);
    p0->count = r1->count;
    p0->interval = r1->interval;
    KeyAnim_CheckKeys(p0, p1, 0x10, r1->interval);
    return;
}
