#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/slot_funcs.h"

extern "C" {
extern int g_EffectSystem;

void EffectSystem_OpenBattle(int arg0, int arg1, int arg2, int arg3)
{
    if (g_EffectSystem & 1) {
        EffectSystem_CloseBattle();
        g_EffectSystem |= 8;
        EffectLists_Create(1);
        Slot_StopById(0);
        g_EffectSystem &= ~0x40;
    }
    EffectSystem_InitStub();
}
}
