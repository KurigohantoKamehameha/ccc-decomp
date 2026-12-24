extern "C" void *g_MainMenuPacks;
extern "C" int MainMenuPacks_IsReady(void *);

extern "C" int MainMenuPacks_IsLoaded(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_IsReady(g_MainMenuPacks);
    return 0;
}
