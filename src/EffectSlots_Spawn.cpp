#include "game/effect_slot.h"

extern "C" {
extern EffectSlot g_EffectSlots[1];
void *EffectSystem_Create(void *, int);
void *EffectSlots_IsEventEffect(void *);

int EffectSlots_Spawn(void *arg, int arg1, int arg2, int arg3)
{
    void *key = EffectSystem_Create(arg, 1);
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
