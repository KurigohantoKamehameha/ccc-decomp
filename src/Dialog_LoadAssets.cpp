extern "C" int g_DialogMotionCount;
extern "C" char D_089B4DAC[];
extern "C" char D_089B4DC8[];
extern "C" char D_089B4DE4[];
extern "C" char g_DialogText[];
extern "C" char g_DialogTextSize[];
extern "C" int LayoutRes_Load(void*, int, int);
extern "C" int LayoutRes_CenterScripts(int);
extern "C" int ResTable_Add(void*, int);
extern "C" int FileRef_Load(void*, void*, void*);
extern "C" int Dialog_LoadAssets(void){ int r0 = LayoutRes_Load((&D_089B4DAC), 0x41E, g_DialogMotionCount); if (r0 == 0) { return 0; } int r1 = LayoutRes_CenterScripts(0x41E); if (r1 == 0) { return 0; } int r2 = ResTable_Add((&D_089B4DC8), 0x41E); if (r2 == 0) { return 0; } FileRef_Load((&D_089B4DE4), (&g_DialogText), (&g_DialogTextSize)); return 0x1; }
