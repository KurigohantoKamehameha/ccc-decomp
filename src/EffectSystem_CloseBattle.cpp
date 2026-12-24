#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/slot_funcs.h"
#include "game/effect_system_globals.h"

extern "C" {

void EffectSystem_CloseBattle(void)
{
    if (g_EffectSystem & 8) {
        EffectLists_Destroy(1);
        Slot_StopById(0);
        g_EffectSystem &= ~8;
    }
    EffectSystem_InitStub();
}
}
