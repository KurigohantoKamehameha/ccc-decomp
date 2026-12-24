extern "C" void *g_MainMenuPacks;
extern "C" void MainMenuPacks_Unload(void *);

extern "C" void MainMenuPacks_Release(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_Unload(g_MainMenuPacks);
}
