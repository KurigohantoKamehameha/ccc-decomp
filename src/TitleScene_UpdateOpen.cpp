extern "C" void *g_TitleScene;
extern "C" int TitleScene_IsPackReady(void *);

extern "C" int TitleScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_TitleScene)
        return TitleScene_IsPackReady(g_TitleScene);
    return 0;
}
