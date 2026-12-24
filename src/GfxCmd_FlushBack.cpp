extern "C" int func_08996A84(void);
extern "C" void GfxCmd_BeginState(void);
extern "C" void GfxCmd_RunLayer(int, int);
extern "C" void GfxCmd_FlushStub(void);
extern "C" void sceGuSetAllStatus(int);
extern "C" int g_GfxLayerCount;
extern "C" void GfxCmd_FlushBack(void){ int i; int s = func_08996A84(); GfxCmd_BeginState(); for (i = 0; i < g_GfxLayerCount; i++) GfxCmd_RunLayer(i, 1); GfxCmd_FlushStub(); sceGuSetAllStatus(s); }
