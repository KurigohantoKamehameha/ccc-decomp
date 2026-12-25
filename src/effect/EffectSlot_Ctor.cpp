#include "game/effect_slot.h"
#include "game/effect_slot_funcs.h"

extern "C" {
void *EffectSlot_Ctor(void *slotArg)
{
    EffectSlot *slot = (EffectSlot *)slotArg;
    slot->id = -1;
    slot->effect = 0;
    slot->time = -1.0f;
    slot->f0C = -1;
    return slot;
}
}
