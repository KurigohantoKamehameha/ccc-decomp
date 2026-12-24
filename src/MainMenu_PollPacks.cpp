extern "C" void *g_MainMenuPacks;
extern "C" void MainMenuPacks_Poll(void *);

extern "C" void MainMenu_PollPacks(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_Poll(g_MainMenuPacks);
}
