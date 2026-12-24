#include "game/effect_slot.h"

extern "C" EffectSlot g_EffectSlots[1];

extern "C" EffectSlot *EffectSlots_Find(Effect *k)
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
