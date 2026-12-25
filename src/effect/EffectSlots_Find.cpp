#include "game/actor_funcs.h"
#include "game/effect.h"
#include "game/effect_bone_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_slot.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_slots_globals.h"
#include "game/effect_system_funcs.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/file_funcs.h"

EffectSlot *EffectSlots_Find(Effect *effect)
{
    EffectSlot *slot = g_EffectSlots;
    for (int i = 0; i < 36; i++, slot++) {
        if ((int)slot->effect == 0)
            continue;
        if ((int)slot->effect == (int)effect)
            return slot;
    }
    return 0;
}
