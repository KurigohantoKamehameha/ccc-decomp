extern "C" int RenderQueue_Select(int);
extern "C" int Gfx_StartList();
extern "C" int Gfx_ResetState();
extern "C" int sceGuClear(int);
extern "C" int GfxCmd_ResetLists();

extern "C" int Frame_Begin(void)
{
    RenderQueue_Select(0);
    Gfx_StartList();
    Gfx_ResetState();
    sceGuClear(0x17);
    int r4 = GfxCmd_ResetLists();
    return r4;
}
