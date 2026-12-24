extern "C" void *g_DemoScene;
extern "C" int DemoScene_IsWaitDone(void *);

extern "C" int DemoScene_UpdateOpen(void)
{
    if (g_DemoScene)
        return DemoScene_IsWaitDone(g_DemoScene);
    return 0;
}
