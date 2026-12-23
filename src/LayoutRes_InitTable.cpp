#include "game/layout_res.h"

extern "C" LayoutResEntry g_LayoutRes[256];
extern "C" int LayoutRes_InitTable(void){ int i; for (i = 0; i < 256; i++) { g_LayoutRes[i].id = -1; g_LayoutRes[i].count = 0; g_LayoutRes[i].offsets = 0; g_LayoutRes[i].data = 0; g_LayoutRes[i].f10 = 0; g_LayoutRes[i].f14 = 0; } return 1; }
