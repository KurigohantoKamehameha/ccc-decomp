#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/slot_funcs.h"
#include "game/effect_system_globals.h"

extern "C" {

void EffectSystem_Close(void)
{
    if (g_EffectSystem & 4) {
        EffectLists_Destroy(0);
        Slot_StopById(0);
        g_EffectSystem &= ~4;
    }
    EffectSystem_InitStub();
}
}
