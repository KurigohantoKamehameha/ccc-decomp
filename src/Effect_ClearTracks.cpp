#include "game/effect.h"

extern "C" int sceVfpuMemset(void *, int, int);

extern "C" int Effect_ClearTracks(Effect *p0)
{
    int r0 = sceVfpuMemset(((char *)p0 + 146), -1, 0x40);
    p0->trackCount = 0;
    p0->lights = 0;
    return r0;
}
