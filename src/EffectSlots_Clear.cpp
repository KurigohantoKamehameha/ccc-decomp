#include "game/effect_slot.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
extern "C" EffectSlot g_EffectSlots[1];
extern "C" int D_08B6CA70[1];
extern "C" int D_08A2B550;

void EffectSlots_Clear(int arg0, int arg1, int arg2, int arg3)
{
    int i;
    EffectSlot *e;
    int j;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
        }
    }
    for (j = 0; j < D_08A2B550; j++) {
        if (D_08B6CA70[j]) {
            EffectSystem_RemovePack(D_08B6CA70[j]);
            File_Free((void *)D_08B6CA70[j]);
            D_08B6CA70[j] = 0;
        }
    }
    D_08A2B550 = 0;
}
