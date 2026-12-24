extern "C" void *g_TitleScene;
extern "C" int TitleScene_IsReleased(void *);

extern "C" int TitleScene_UpdateClose(void)
{
    if (g_TitleScene)
        return TitleScene_IsReleased(g_TitleScene);
    return 0;
}
