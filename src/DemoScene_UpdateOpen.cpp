extern "C" void *g_DemoScene;
extern "C" int DemoScene_IsWaitDone(void *);

extern "C" int DemoScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_DemoScene)
        return DemoScene_IsWaitDone(g_DemoScene);
    return 0;
}
