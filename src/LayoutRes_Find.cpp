#include "game/layout_res.h"
struct LayoutRes;
extern "C" LayoutResEntry g_LayoutRes[256];

extern "C" LayoutRes *LayoutRes_Find(int id)
{
    LayoutResEntry *e = g_LayoutRes;
    int i;
    for (i = 0; i < 256; i++, e++) {
        if (e->id == id && e->scripts != 0)
            break;
    }
    if (i == 256)
        return 0;
    return (LayoutRes *)e;
}
