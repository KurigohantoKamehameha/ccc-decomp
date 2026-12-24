extern "C" void *g_DemoScene;
extern "C" void DemoScene_Release(void *);

extern "C" void DemoScene_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_DemoScene)
        DemoScene_Release(g_DemoScene);
}
