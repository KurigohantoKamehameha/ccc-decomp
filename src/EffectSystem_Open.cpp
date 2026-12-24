#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/slot_funcs.h"

extern "C" {
extern int g_EffectSystem;

void EffectSystem_Open(void)
{
    if (g_EffectSystem & 1) {
        EffectSystem_Close();
        g_EffectSystem |= 4;
        EffectLists_Create(0);
        Slot_StopById(0);
    }
    EffectSystem_InitStub();
}
}
