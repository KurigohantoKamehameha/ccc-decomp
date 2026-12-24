#include "game/funcs.h"

struct T {
    char pad[0x44];
    void *vt;
    char p[0x50 - 0x48];
    char a[0x60];
    char b[4];
};

extern "C" char AreaRoute_vtable[1];
extern "C" void *g_AreaRoute;

extern "C" void AreaRoute_Dtor(struct T *t, int f)
{
    if (t) {
        t->vt = AreaRoute_vtable;
        AreaRoute_ReleasePack(t);
        g_AreaRoute = 0;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
