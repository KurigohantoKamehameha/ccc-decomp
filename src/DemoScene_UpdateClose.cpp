extern "C" void *g_DemoScene;
extern "C" int DemoScene_IsReleased(void *);

extern "C" int DemoScene_UpdateClose(void)
{
    if (g_DemoScene)
        return DemoScene_IsReleased(g_DemoScene);
    return 0;
}
