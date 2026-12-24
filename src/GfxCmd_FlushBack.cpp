extern "C" int sceGuGetAllStatus(void);
extern "C" void GfxCmd_BeginState(void);
extern "C" void GfxCmd_RunLayer(int, int);
extern "C" void GfxCmd_FlushStub(void);
extern "C" void sceGuSetAllStatus(int);
extern "C" int g_GfxLayerCount;

extern "C" void GfxCmd_FlushBack(int arg0, int arg1, int arg2, int arg3)
{
    int i;
    int s = sceGuGetAllStatus();
    GfxCmd_BeginState();
    for (i = 0; i < g_GfxLayerCount; i++)
        GfxCmd_RunLayer(i, 1);
    GfxCmd_FlushStub();
    sceGuSetAllStatus(s);
}
