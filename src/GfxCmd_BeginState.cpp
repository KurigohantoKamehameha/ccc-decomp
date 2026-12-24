extern "C" {
extern int g_CurrentBlend;
extern int g_CurrentTextureId;
extern int g_CurrentTexture;
int Gfx_BindTexture(...);
int sceGuDisable(...);
int sceGuShadeModel(...);
int sceGuBlendFunc(...);
int sceGuDepthMask(...);
int sceGuSetStatus(...);
int sceGuEnable(...);
int sceGuTexFilter(...);
int sceGuTexFunc(...);
int sceGuTexWrap(...);

void GfxCmd_BeginState(void)

{
    sceGuDisable(3);
    sceGuDisable(1);
    sceGuDepthMask(1);
    sceGuDisable(6);
    sceGuDisable(5);
    sceGuTexFilter(0, 0);
    sceGuTexFunc(0, 1);
    sceGuShadeModel(1);
    sceGuTexWrap(1, 1);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuEnable(4);
    sceGuSetStatus(0x15, 0);
    Gfx_BindTexture(0, -1, -0x1);
    g_CurrentTextureId = 0xffffffff;
    g_CurrentTexture = 0;
    g_CurrentBlend = 0xffffffff;
}
}
