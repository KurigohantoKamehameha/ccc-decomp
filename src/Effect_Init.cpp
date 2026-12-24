#include "game/effect.h"

extern "C" int EffectRef_Clear();
extern "C" int Effect_ResetTransform(Effect *);
extern "C" int Effect_ClearTracks(Effect *);
extern "C" int EffectHandle_New();

extern "C" int Effect_Init(Effect *p0)
{
    EffectRef_Clear();
    Effect_ResetTransform(p0);
    Effect_ClearTracks(p0);
    int r3 = EffectHandle_New();
    p0->skeleton = r3;
    int r4 = EffectHandle_New();
    p0->fFC = r4;
    int r5 = EffectHandle_New();
    p0->f100 = r5;
    return r5;
}
