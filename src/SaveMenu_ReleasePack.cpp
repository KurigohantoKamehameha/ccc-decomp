#include "game/screen_state.h"
#include "game/save_menu.h"
#include "game/pak_funcs.h"
#include "game/save_menu_funcs.h"
extern "C" char s_pack_savemenu_pak[];
extern "C" const ScreenStateFunc SaveMenu_Finish_method;

void SaveMenu_ReleasePack(SaveMenu *menu)
{
    Pak_Release((int)((&s_pack_savemenu_pak)));
    SaveMenu_SetState(&menu->state, SaveMenu_Finish_method, 0);
}
