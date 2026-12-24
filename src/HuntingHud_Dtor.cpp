#include "game/hunting_hud.h"
#include "game/hunting_hud_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
extern "C" char HuntingHud_vtable[1];

void HuntingHud_Dtor(HuntingHud *huntingHud, int f)
{
    if (huntingHud) {
        huntingHud->vtable = HuntingHud_vtable;
        Task_Dtor((Task *)huntingHud, 0);
        if (f & 1)
            Mem_Free(huntingHud);
    }
}
