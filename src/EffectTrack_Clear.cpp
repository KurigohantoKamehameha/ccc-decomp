#include "game/effect_track.h"

extern "C" int sceVfpuMemset(void *, int, int);

extern "C" int EffectTrack_Clear(EffectTrack *p0)
{
    p0->data = 0;
    p0->flags = 0;
    p0->startFrame = 0;
    p0->id = -1;
    p0->liveCount = 0;
    p0->emitterCount = 0;
    int r0 = sceVfpuMemset(((char *)p0 + 8), -1, 0x40);
    return r0;
}
