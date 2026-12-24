extern "C" void *g_TitleScene;
extern "C" void Title_ReleasePack(void *);

extern "C" void TitleScene_Close(void)
{
    if (g_TitleScene)
        Title_ReleasePack(g_TitleScene);
}
