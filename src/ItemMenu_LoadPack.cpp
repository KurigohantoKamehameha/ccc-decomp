#include "game/screen_state.h"
#include "game/item_menu.h"
#include "game/state_prop.h"
#include "game/item_menu_funcs.h"
#include "game/pak_funcs.h"

extern "C" char s_pack_itemmenu[1];
extern "C" const ScreenStateFunc ItemMenu_LoadAssets_method;

void ItemMenu_LoadPack(ItemMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_itemmenu, 0, -1, 0, 0);
        ItemMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            ItemMenu_SetState(&menu->state, ItemMenu_LoadAssets_method, false);
        break;
    }
}
