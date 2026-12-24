#include "game/effect_slot.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_system_funcs.h"

extern "C" {
extern EffectSlot g_EffectSlots[1];

int EffectSlots_Spawn(void *arg, int arg1, int arg2, int arg3)
{
    void *key = EffectSystem_Create((int)arg, 1);
    int result = -1;
    int i;
    EffectSlot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; ++i, ++slot) {
        if (slot->effect == key)
            break;
        if (!slot->effect) {
            slot->effect = (Effect *)key;
            slot->id = (int)EffectSlots_IsEventEffect(key);
            result = i;
            break;
        }
    }
    return result;
}
}
