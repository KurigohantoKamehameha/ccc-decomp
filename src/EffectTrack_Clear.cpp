#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/vfpu_funcs.h"

void EffectTrack_Clear(EffectTrack *effectTrack)
{
    effectTrack->data = 0;
    effectTrack->flags = 0;
    effectTrack->startFrame = 0;
    effectTrack->id = -1;
    effectTrack->liveCount = 0;
    effectTrack->emitterCount = 0;
    sceVfpuMemset((unsigned char *)((char *)effectTrack + 8), -1, 0x40);
}
