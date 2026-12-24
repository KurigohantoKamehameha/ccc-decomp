extern "C" char g_MainMenu[];

extern "C" void *MainMenu_GetInstance(void)
{
    return g_MainMenu;
}
