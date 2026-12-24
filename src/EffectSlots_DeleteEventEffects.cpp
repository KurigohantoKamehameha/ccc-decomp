#include "game/effect_slot.h"
#include "game/effect.h"

extern "C" EffectSlot g_EffectSlots[1];
extern "C" void Effect_Delete(Effect *);

extern "C" void EffectSlots_DeleteEventEffects(int arg0, int arg1, int arg2, int arg3)
{
    int i;
    EffectSlot *e;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect && e->id == 1) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
        }
    }
}
