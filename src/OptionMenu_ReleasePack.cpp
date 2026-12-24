#include "game/screen_state.h"
#include "game/option_menu.h"
#include "game/option_menu_funcs.h"
#include "game/pak_funcs.h"
extern "C" char s_pack_optionmenu_pak[];
extern "C" const ScreenStateFunc OptionMenu_Finish_method;

void OptionMenu_ReleasePack(OptionMenu *menu)
{
    Pak_Release((int)((&s_pack_optionmenu_pak)));
    OptionMenu_SetState(&menu->state, OptionMenu_Finish_method, 0);
}
