#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"

void EffectSystem_ResetEffects(void)
{
    int r0 = EffectSystem_IsFieldOpen();
    if (r0 == 0) {
        return;
    }
    EffectLists_Destroy(0);
    EffectLists_Create(0);
    return;
}
