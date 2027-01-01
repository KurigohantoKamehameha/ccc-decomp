#include "game/addr.h"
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
        return AS_POINTER(entry->scripts);
    {
        int j = 0;
        if (j < entry->count) {
            int *used = (int *)AS_POINTER(entry->used);
            do {
                if (*used == 0) {
                    *used = 1;
                    return AS_POINTER(entry->scripts + j * 0xE0);
                }
                j++;
                used++;
            } while (j < entry->count);
        }
    }
    return 0;
}
