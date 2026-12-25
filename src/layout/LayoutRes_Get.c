#include "game/layout_res.h"
#include "game/layout_res_globals.h"

void *LayoutRes_Get(int id, int mode)
{
    int i;
    LayoutResEntry *r;
    i = 0;
    r = g_LayoutRes;
    do {
        if (r->id == id && r->scripts != 0)
            break;
        i++;
        r++;
    } while (i < 0x100);
    if (i == 0x100)
        return 0;
    if (mode == 1)
        return r->scripts;
    {
        int j = 0;
        if (j < r->count) {
            int *u = r->used;
            do {
                if (*u == 0) {
                    *u = 1;
                    return r->scripts + j * 0xE0;
                }
                j++;
                u++;
            } while (j < r->count);
        }
    }
    return 0;
}
