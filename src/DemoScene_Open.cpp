extern "C" void *g_DemoScene;
extern "C" void DemoScene_StartWait(void *);

extern "C" void DemoScene_Open(void)
{
    if (g_DemoScene)
        DemoScene_StartWait(g_DemoScene);
}
