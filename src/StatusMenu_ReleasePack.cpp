#include "game/screen_state.h"
#include "game/status_menu.h"
#include "game/pak_funcs.h"
#include "game/status_menu_funcs.h"
extern "C" char s_pack_statusmenu_pak[];
extern "C" const ScreenStateFunc StatusMenu_Finish_method;

void StatusMenu_ReleasePack(StatusMenu *menu)
{
    Pak_Release((int)((&s_pack_statusmenu_pak)));
    StatusMenu_SetState(&menu->state, StatusMenu_Finish_method, 0);
}
