#include "game/effect_context_funcs.h"

void EffectContext_BeginUpdate(Effect *effect)
{
    EffectContext_SetEffect((int)effect);
    EffectContext_UpdateInverse();
    EffectContext_BeginUpdateStub();
}
