extern "C" void *g_MainMenuPacks;
extern "C" void MainMenuPacks_UpdateLoad(void *);

extern "C" void MainMenuPacks_Update(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_UpdateLoad(g_MainMenuPacks);
}
