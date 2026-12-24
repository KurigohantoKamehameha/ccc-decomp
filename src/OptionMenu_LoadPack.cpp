#include "game/screen_state.h"
#include "game/option_menu.h"
#include "game/state_prop.h"
#include "game/option_menu_funcs.h"
#include "game/pak_funcs.h"

extern "C" char s_pack_optionmenu[1];
extern "C" const ScreenStateFunc OptionMenu_LoadAssets_method;

void OptionMenu_LoadPack(OptionMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_optionmenu, 0, -1, 0, 0);
        OptionMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            OptionMenu_SetState(&menu->state, OptionMenu_LoadAssets_method, false);
        break;
    }
}
