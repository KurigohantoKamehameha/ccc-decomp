#include "game/effect_slot.h"
#include "game/funcs.h"
#include "game/effect.h"
extern "C" EffectSlot g_EffectSlots[1];
extern "C" int D_08B6CA70[1];
extern "C" int D_08A2B550;
extern "C" void Effect_Delete(Effect *);
extern "C" void EffectSystem_RemovePack(int);

extern "C" void EffectSlots_Clear(int arg0, int arg1, int arg2, int arg3)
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
            File_Free(D_08B6CA70[j]);
            D_08B6CA70[j] = 0;
        }
    }
    D_08A2B550 = 0;
}
