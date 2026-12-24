#include "game/layout_res.h"

extern "C" LayoutResEntry g_LayoutRes[256];

extern "C" int LayoutRes_InitTable(void)
{
    int i;
    for (i = 0; i < 256; i++) {
        g_LayoutRes[i].id = -1;
        g_LayoutRes[i].count = 0;
        g_LayoutRes[i].used = 0;
        g_LayoutRes[i].scripts = 0;
        g_LayoutRes[i].partNames = 0;
        g_LayoutRes[i].vars = 0;
    }
    return 1;
}
