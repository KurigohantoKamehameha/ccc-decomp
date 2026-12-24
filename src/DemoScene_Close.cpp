extern "C" void *g_DemoScene;
extern "C" void DemoScene_Release(void *);

extern "C" void DemoScene_Close(void)
{
    if (g_DemoScene)
        DemoScene_Release(g_DemoScene);
}
