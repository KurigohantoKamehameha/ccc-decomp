#include "game/funcs.h"
#include "game/protos.h"
#include "game/effect_slot.h"
#include "game/actor_funcs.h"

extern "C" {
extern EffectSlot g_EffectSlots[0x24];

int EffectSlots_CountByActor(int a, int arg1, int arg2, int arg3)
{
    int n = 0;
    int id = (int)Actor_FindByName((const char *)a);
    int i;
    for (i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->target == (void *)id)
            n++;
    }
    return n;
}
}
