#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/effect_handle_funcs.h"
#include "game/effect_ref_funcs.h"

int Effect_Init(Effect *p0)
{
    EffectRef_Clear(p0);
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
