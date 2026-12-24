#include "game/effect_slot.h"
#include "game/effect.h"
#include "game/actor_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_slots_funcs.h"

extern "C" EffectSlot g_EffectSlots[36];

void EffectSlots_DeleteFirstByActor(char *name, int arg1, int arg2, int arg3)
{
    void *a = Actor_FindByName(name);
    EffectSlot *s = g_EffectSlots;
    for (int i = 0; i < 36; i++, s++) {
        if (s->effect && s->effect->target == a) {
            Effect_Delete(s->effect);
            *s = EffectSlot();
            break;
        }
    }
}
