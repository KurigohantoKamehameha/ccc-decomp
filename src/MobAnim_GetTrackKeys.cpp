#include "game/mob_anim.h"

struct P {
    int a;
    char *b;
};

extern "C" char *MobAnim_GetTrackKeys(MobAnim *h, int n)
{
    int s = 0;
    int i;
    char *b;
    for (i = 0; i < n; i++)
        s += ((P *)h->tracks)[i].a;
    b = (char *)(h->trackCount * 8 + (int)h) + 0x10;
    if (h->flags & 2)
        return b + s * 0x34;
    return b + s * 0x28;
}
