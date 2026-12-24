#include "game/effect_slot.h"
#include "game/effect_slots_funcs.h"

extern "C" EffectSlot g_EffectSlots[1];

EffectSlot *EffectSlots_Find(Effect *k)
{
    EffectSlot *e = g_EffectSlots;
    for (int i = 0; i < 36; i++, e++) {
        if ((int)e->effect == 0)
            continue;
        if ((int)e->effect == (int)k)
            return e;
    }
    return 0;
}
