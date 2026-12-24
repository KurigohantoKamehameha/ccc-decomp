#include "game/effect.h"
#include "game/effect_funcs.h"

extern "C" int EffectLists_Delete();

int Effect_Delete(Effect *p0)
{
    if (!(p0 == 0)) {
        p0->updateCallback = 0;
        p0->drawCallback = 0;
        p0->updateArg = 0;
        p0->drawArg = 0;
        p0->bone = 0;
        p0->target = 0;
        p0->fF4 = 0;
        p0->callbackFlags = 0;
    }
    int r0 = EffectLists_Delete();
    return r0;
}
