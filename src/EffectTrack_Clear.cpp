#include "game/effect_track.h"

extern "C" int sceVfpuMemset(void*, int, int);
extern "C" int EffectTrack_Clear(EffectTrack* p0){ p0->f0 = 0; p0->f4 = 0; p0->f6 = 0; p0->f48 = -1; p0->f4A = 0; p0->f4B = 0; int r0 = sceVfpuMemset(((char*)p0 + 8), -1, 0x40); return r0; }
