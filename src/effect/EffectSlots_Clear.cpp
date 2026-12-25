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

extern "C" {
extern int g_LoadedEffectPacks[1];
extern int g_LoadedEffectPackCount;
}

void EffectSlots_Clear(void)
{
    int i;
    EffectSlot *slot;
    int j;
    for (i = 0, slot = g_EffectSlots; i < 36; i++, slot++) {
        if (slot->effect) {
            Effect_Delete(slot->effect);
            *slot = EffectSlot();
        }
    }
    for (j = 0; j < g_LoadedEffectPackCount; j++) {
        if (g_LoadedEffectPacks[j]) {
            EffectSystem_RemovePack(g_LoadedEffectPacks[j]);
            File_Free((void *)g_LoadedEffectPacks[j]);
            g_LoadedEffectPacks[j] = 0;
        }
    }
    g_LoadedEffectPackCount = 0;
}
