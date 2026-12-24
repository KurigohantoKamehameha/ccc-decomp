#include "game/funcs.h"
#include "game/tutorial.h"
extern "C" char Tutorial_vtable[1];
extern "C" void *g_Tutorial;
extern "C" void Tutorial_Unload(struct Tutorial *);

extern "C" void Tutorial_Dtor(struct Tutorial *tutorial, int f)
{
    if (tutorial) {
        tutorial->vtable = Tutorial_vtable;
        Tutorial_Unload(tutorial);
        g_Tutorial = 0;
        Task_Dtor(tutorial, 0);
        if (f & 1)
            Mem_Free(tutorial);
    }
}
