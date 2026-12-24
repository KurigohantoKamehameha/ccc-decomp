#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/vfpu_funcs.h"

int Effect_ClearTracks(Effect *p0)
{
    int r0 = (int)sceVfpuMemset((unsigned char *)((char *)p0 + 146), -1, 0x40);
    p0->trackCount = 0;
    p0->lights = 0;
    return r0;
}
