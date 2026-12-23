#include "game/layout_res.h"

extern LayoutResEntry g_LayoutRes[0x100];
void *LayoutRes_Get(int id, int mode)
{
    int i;
    LayoutResEntry *r;
    i = 0;
    r = g_LayoutRes;
    do {
        if (r->id == id && r->fC != 0)
            break;
        i++;
        r++;
    } while (i < 0x100);
    if (i == 0x100)
        return 0;
    if (mode == 1)
        return r->fC;
    {
        int j = 0;
        if (j < r->f4) {
            int *u = r->f8;
            do {
                if (*u == 0) {
                    *u = 1;
                    return r->fC + j * 0xE0;
                }
                j++;
                u++;
            } while (j < r->f4);
        }
    }
    return 0;
}
