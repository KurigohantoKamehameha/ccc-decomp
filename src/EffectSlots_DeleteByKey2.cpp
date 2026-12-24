#include "game/effect_slot.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_slots_globals.h"

void EffectSlots_DeleteByKey2(int key)
{
    int i;
    EffectSlot *e;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect && e->effect->key2 == key) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
            break;
        }
    }
}
