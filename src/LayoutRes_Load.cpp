#include "game/layout_res.h"
extern "C" LayoutResEntry g_LayoutRes[256];
extern "C" void *LayoutRes_LoadScripts(void *, LayoutResEntry *, int, void *);

extern "C" void *LayoutRes_Load(const char *a, int id, void *b)
{
    int i;
    LayoutResEntry *e;
    for (i = 0, e = g_LayoutRes; i < 256; i++, e++) {
        if (e->scripts == 0)
            break;
        if (e->id == id)
            return 0;
    }
    if (i == 256)
        return 0;
    return LayoutRes_LoadScripts((void *)a, e, id, b);
}
