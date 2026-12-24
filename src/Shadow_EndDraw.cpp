extern "C" void sceGuDepthMask(int);
extern "C" void sceGuTexMapMode(int, int, int);
extern "C" void sceGuSetAllStatus(int);
extern "C" int g_ShadowSavedState;

extern "C" void Shadow_EndDraw(void *arg)
{
    sceGuDepthMask(0);
    sceGuTexMapMode(0, 0, 0);
    sceGuSetAllStatus(g_ShadowSavedState);
}
