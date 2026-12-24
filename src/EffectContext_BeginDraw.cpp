#include "game/effect_context_funcs.h"

void EffectContext_BeginDraw(Effect *effect)
{
    EffectContext_SetEffect((int)effect);
    EffectContext_UpdateWorldView();
}
