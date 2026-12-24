#include "game/beginning.h"
#include "game/beginning_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
extern "C" char Beginning_vtable[1];
extern "C" void *g_Beginning;

void Beginning_Dtor(Beginning *t, int f)
{
    if (t) {
        t->vtable = Beginning_vtable;
        Beginning_ReleasePack(t);
        g_Beginning = 0;
        Task_Dtor((Task *)t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
