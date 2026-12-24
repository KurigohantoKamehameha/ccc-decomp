#include "game/funcs.h"
#include "game/hunting_hud.h"
extern "C" char HuntingHud_vtable[1];

extern "C" void HuntingHud_Dtor(HuntingHud *huntingHud, int f)
{
    if (huntingHud) {
        huntingHud->vtable = HuntingHud_vtable;
        Task_Dtor(huntingHud, 0);
        if (f & 1)
            Mem_Free(huntingHud);
    }
}
