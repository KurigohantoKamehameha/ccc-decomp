extern "C" int sceGuGetAllStatus(void);
extern "C" void GfxCmd_BeginState(void);
extern "C" void GfxCmd_RunLayer(int, int);
extern "C" void GfxCmd_FlushStub(void);
extern "C" void sceGuSetAllStatus(int);
extern "C" int g_GfxLayerCount;
extern "C" void PrimFilter_Capture(void);

extern "C" void GfxCmd_FlushFront(void)
{
    int i;
    int s;
    PrimFilter_Capture();
    s = sceGuGetAllStatus();
    GfxCmd_BeginState();
    for (i = 0; i < g_GfxLayerCount; i++)
        GfxCmd_RunLayer(i, 0);
    GfxCmd_FlushStub();
    sceGuSetAllStatus(s);
}
