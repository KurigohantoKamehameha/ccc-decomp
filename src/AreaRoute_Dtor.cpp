#include "game/area_route_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/area_route_globals.h"

struct T {
    char pad[0x44];
    void *vt;
    char p[0x50 - 0x48];
    char a[0x60];
    char b[4];
};

extern "C" char AreaRoute_vtable[1];

void AreaRoute_Dtor(void *t, int f)
{
    if ((T *)t) {
        ((T *)t)->vt = AreaRoute_vtable;
        AreaRoute_ReleasePack((AreaRoute *)((T *)t));
        g_AreaRoute = 0;
        Task_Dtor((Task *)((T *)t), 0);
        if (f & 1)
            Mem_Free((T *)t);
    }
}
