extern "C" void *g_TitleScene;
extern "C" void Title_ReleasePack(void *);

extern "C" void TitleScene_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_TitleScene)
        Title_ReleasePack(g_TitleScene);
}
