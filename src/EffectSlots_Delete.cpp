#include "game/effect_slot.h"

extern "C" EffectSlot g_EffectSlots[1];
extern "C" void Effect_Delete(void *);

extern "C" void EffectSlots_Delete(void *o, int arg1, int arg2, int arg3)
{
    int i;
    EffectSlot *e;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect && e->effect == o) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
            break;
        }
    }
}
