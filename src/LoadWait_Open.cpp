extern "C" void *g_LoadWait;
extern "C" void LoadWait_ShowScreen(void *);

extern "C" void LoadWait_Open(void)
{
    if (g_LoadWait)
        LoadWait_ShowScreen(g_LoadWait);
}
