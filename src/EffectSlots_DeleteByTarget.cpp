#include "game/effect_slot.h"
#include "game/effect.h"

extern "C" EffectSlot g_EffectSlots[1];
extern "C" void Effect_Delete(Effect *);

extern "C" void EffectSlots_DeleteByTarget(int key, int arg1, int arg2, int arg3)
{
    int i;
    EffectSlot *e;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect && ((int)e->effect->target) == key) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
        }
    }
}
