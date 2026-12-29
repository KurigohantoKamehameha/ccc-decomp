#include "game/layout_res.h"
#include "game/layout_res_globals.h"

void *LayoutRes_Get(int id, int mode)
{
    int i;
    LayoutResEntry *entry;
    i = 0;
    entry = g_LayoutRes;
    do {
        if (entry->id == id && entry->scripts != 0)
            break;
        i++;
        entry++;
    } while (i < 0x100);
    if (i == 0x100)
        return 0;
    if (mode == 1)
        return entry->scripts;
    {
        int j = 0;
        if (j < entry->count) {
            int *u = entry->used;
            do {
                if (*u == 0) {
                    *u = 1;
                    return entry->scripts + j * 0xE0;
                }
                j++;
                u++;
            } while (j < entry->count);
        }
    }
    return 0;
}
