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
extern char EffectSlot_Ctor[];
extern int __vec_new(void *, int, int, void *);
}

void EffectSlots_InitGlobal(void)
{
    __vec_new(&g_EffectSlots, 0x24, 0x10, &EffectSlot_Ctor);
}
