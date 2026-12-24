#include "game/funcs.h"
#include "game/hunting_hud.h"
extern "C" char HuntingHud_vtable[1];

extern "C" void HuntingHud_Dtor(struct HuntingHud *t, int f)
{
    if (t) {
        t->vtable = HuntingHud_vtable;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
