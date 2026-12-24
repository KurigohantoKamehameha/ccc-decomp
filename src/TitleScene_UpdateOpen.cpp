extern "C" void *g_TitleScene;
extern "C" int TitleScene_IsPackReady(void *);

extern "C" int TitleScene_UpdateOpen(void)
{
    if (g_TitleScene)
        return TitleScene_IsPackReady(g_TitleScene);
    return 0;
}
