#include "game/main_menu_funcs.h"
#include "game/main_menu_globals.h"

extern "C" char g_MainMenuDtorNode[];
extern "C" int __record_needed_destruction(void *);

void MainMenu_InitGlobal(void)
{
    MainMenu_Ctor((MainMenu *)(&g_MainMenu));
    __record_needed_destruction((&g_MainMenuDtorNode));
}
