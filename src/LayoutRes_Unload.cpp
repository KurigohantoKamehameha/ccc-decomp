#include "game/layout_res.h"
extern "C" LayoutResEntry g_LayoutRes[256];
extern "C" void LayoutRes_FreeSlot(int);

extern "C" void LayoutRes_Unload(int id)
{
    int i;
    LayoutResEntry *e;
    for (i = 0, e = g_LayoutRes; i < 256; i++, e++) {
        if (e->id == id && e->scripts != 0)
            break;
    }
    if (i != 256)
        LayoutRes_FreeSlot(i);
}
