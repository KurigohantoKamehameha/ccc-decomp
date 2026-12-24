#include "game/effect_slot.h"
#include "game/effect_slots_funcs.h"

extern "C" {
extern EffectSlot g_EffectSlots[1];

void EffectSlots_Add(void *p, int arg1, int arg2, int arg3)
{
    int i;
    EffectSlot *s = g_EffectSlots;
    for (i = 0; i < 36; i++, s++) {
        if (s->effect == p)
            break;
        if (!s->effect) {
            s->effect = (Effect *)p;
            s->id = EffectSlots_IsEventEffect(p);
            break;
        }
    }
}
}
