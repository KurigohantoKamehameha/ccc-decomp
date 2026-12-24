#include "game/screen_state.h"
#include "game/save_menu.h"
#include "game/state_prop.h"
#include "game/save_menu_funcs.h"
#include "game/pak_funcs.h"

extern "C" char s_pack_savemenu[1];
extern "C" const ScreenStateFunc SaveMenu_LoadAssets_method;

void SaveMenu_LoadPack(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_savemenu, 0, -1, 0, 0);
        SaveMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            SaveMenu_SetState(&menu->state, SaveMenu_LoadAssets_method, false);
        break;
    }
}
