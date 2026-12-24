extern "C" void *g_TitleScene;
extern "C" void Title_RequestPack(void *);

extern "C" void TitleScene_Open(void)
{
    if (g_TitleScene)
        Title_RequestPack(g_TitleScene);
}
