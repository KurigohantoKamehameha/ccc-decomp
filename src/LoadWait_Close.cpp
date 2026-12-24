extern "C" void *g_LoadWait;
extern "C" void LoadWait_HideScreen(void *);

extern "C" void LoadWait_Close(void)
{
    if (g_LoadWait)
        LoadWait_HideScreen(g_LoadWait);
}
