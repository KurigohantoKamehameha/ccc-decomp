#include "game/funcs.h"
#include "game/beginning.h"
extern "C" char Beginning_vtable[1];
extern "C" void *g_Beginning;

extern "C" void Beginning_Dtor(struct Beginning *t, int f)
{
    if (t) {
        t->vtable = Beginning_vtable;
        Beginning_ReleasePack(t);
        g_Beginning = 0;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
