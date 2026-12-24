#include "game/tutorial.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/tutorial_funcs.h"
#include "game/tutorial_globals.h"
extern "C" char Tutorial_vtable[1];

void Tutorial_Dtor(Tutorial *tutorial, int f)
{
    if (tutorial) {
        tutorial->vtable = Tutorial_vtable;
        Tutorial_Unload(tutorial);
        g_Tutorial = 0;
        Task_Dtor((Task *)tutorial, 0);
        if (f & 1)
            Mem_Free(tutorial);
    }
}
