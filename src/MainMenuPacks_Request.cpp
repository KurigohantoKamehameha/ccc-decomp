extern "C" void *g_MainMenuPacks;
extern "C" int MainMenuPacks_StartLoad(void *);

extern "C" int MainMenuPacks_Request(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_StartLoad(g_MainMenuPacks);
    return 0;
}
