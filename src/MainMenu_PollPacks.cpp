#include "game/main_menu_funcs.h"
#include "game/main_menu_packs_globals.h"

extern "C" void MainMenuPacks_Poll(void *);

void MainMenu_PollPacks(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_Poll(g_MainMenuPacks);
}
