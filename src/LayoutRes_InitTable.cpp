struct S { int id; int a, b, c, d, e; };
extern "C" S g_LayoutRes[256];
extern "C" int LayoutRes_InitTable(void){ int i; for (i = 0; i < 256; i++) { g_LayoutRes[i].id = -1; g_LayoutRes[i].a = 0; g_LayoutRes[i].b = 0; g_LayoutRes[i].c = 0; g_LayoutRes[i].d = 0; g_LayoutRes[i].e = 0; } return 1; }
