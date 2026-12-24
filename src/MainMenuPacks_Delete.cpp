extern "C" int g_MainMenuPacks;
extern "C" int MainMenuPacks_Dtor(int, int);

extern "C" void MainMenuPacks_Delete(void)
{
    if (g_MainMenuPacks == 0) {
        return;
    }
    MainMenuPacks_Dtor(g_MainMenuPacks, 3);
    g_MainMenuPacks = 0;
}
