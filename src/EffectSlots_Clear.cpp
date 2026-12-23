#include "game/funcs.h"
struct O { char pad[0x160]; int key; };
struct Slot { int id; O *o; float f; int x; Slot() : id(-1), o(0), f(-1.0f), x(-1) {} };
extern "C" Slot D_08B6CB00[1];
extern "C" int D_08B6CA70[1];
extern "C" int D_08A2B550;
extern "C" void Effect_Delete(O *);
extern "C" void EffectSystem_RemovePack(int);
extern "C" void EffectSlots_Clear(void)
{
    int i;
    Slot *e;
    int j;
    for (i = 0, e = D_08B6CB00; i < 36; i++, e++) {
        if (e->o) {
            Effect_Delete(e->o);
            *e = Slot();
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
