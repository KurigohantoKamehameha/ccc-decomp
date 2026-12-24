extern "C" int MainMenuPacks_IsReady(int, int, int, int);

extern "C" void MainMenuPacks_Poll(int assets, int b, int c, int d)
{
    MainMenuPacks_IsReady(assets, b, c, d);
}
