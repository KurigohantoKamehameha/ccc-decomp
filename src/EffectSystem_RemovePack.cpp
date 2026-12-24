#include "game/effect_system_funcs.h"
#include "game/slot_funcs.h"

extern "C" int g_EffectSystem;

void EffectSystem_RemovePack(int p0)
{
    if ((g_EffectSystem & 0x1) == 0) {
        return;
    }
    if (p0 == 0) {
        return;
    }
    Slot_StopById(p0);
    return;
}
