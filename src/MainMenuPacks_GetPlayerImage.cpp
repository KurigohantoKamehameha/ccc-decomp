extern "C" void *g_MainMenuPacks;
extern "C" int MainMenuPacks_GetPlayerId(void *);

extern "C" int MainMenuPacks_GetPlayerImage(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_GetPlayerId(g_MainMenuPacks);
    return -1;
}
