#include "game/funcs.h"
#include "game/hunting_get.h"
extern "C" char HuntingGet_vtable[1];
extern "C" void *g_HuntingGet;
extern "C" void HuntingGet_Unload(struct HuntingGet *);

extern "C" void HuntingGet_Dtor(struct HuntingGet *t, int f)
{
    if (t) {
        t->vtable = HuntingGet_vtable;
        HuntingGet_Unload(t);
        g_HuntingGet = 0;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
