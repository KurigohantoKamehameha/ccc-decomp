#include "game/funcs.h"
#include "game/protos.h"
#include "game/effect_slot.h"
#include "game/actor_funcs.h"

extern "C" {
extern EffectSlot g_EffectSlots[0x24];

Effect *EffectSlots_GetByActor(int a, int nth, int arg2, int arg3)
{
    int n = 0;
    Effect *r = 0;
    int id = (int)Actor_FindByName((const char *)a);
    int i;
    for (i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->target == (void *)id) {
            if (n == nth) {
                r = g_EffectSlots[i].effect;
                break;
            }
            n++;
        }
    }
    return r;
}
}
