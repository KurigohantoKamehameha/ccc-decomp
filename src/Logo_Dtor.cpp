#include "game/logo.h"
#include "game/logo_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
extern "C" char Logo_vtable[1];

void Logo_Dtor(Logo *logo, int f)
{
    if (logo) {
        logo->vtable = Logo_vtable;
        Surface_Dtor((Surface *)logo->surface, 2);
        Task_Dtor((Task *)logo, 0);
        if (f & 1)
            Mem_Free(logo);
    }
}
