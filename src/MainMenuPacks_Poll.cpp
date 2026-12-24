extern "C" int MainMenuPacks_IsReady(int, int, int, int);

extern "C" int MainMenuPacks_Poll(int assets, int b, int c, int d)
{
    return MainMenuPacks_IsReady(assets, b, c, d);
}
