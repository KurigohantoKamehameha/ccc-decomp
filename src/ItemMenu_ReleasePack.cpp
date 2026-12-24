#include "game/screen_state.h"
#include "game/item_menu.h"
#include "game/item_menu_funcs.h"
#include "game/pak_funcs.h"
extern "C" char s_pack_itemmenu_pak[];
extern "C" const ScreenStateFunc ItemMenu_Finish_method;

void ItemMenu_ReleasePack(ItemMenu *menu)
{
    Pak_Release((int)((&s_pack_itemmenu_pak)));
    ItemMenu_SetState(&menu->state, ItemMenu_Finish_method, 0);
}
