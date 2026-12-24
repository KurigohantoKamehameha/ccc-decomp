extern "C" int MainMenuPacks_IsReady(int, int, int, int);
extern "C" int MainMenuPacks_Poll(int a, int b, int c, int d)
{
    return MainMenuPacks_IsReady(a, b, c, d);
}
