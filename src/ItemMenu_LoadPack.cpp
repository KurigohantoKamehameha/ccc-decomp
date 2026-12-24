#include "game/item_menu.h"
#include "game/state_prop.h"
#include "game/item_menu_funcs.h"

extern "C" char s_pack_itemmenu[1];
extern "C" MethodPtr ItemMenu_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" int Pak_PendingCount(void);
extern "C" void ItemMenu_SetState(void *, const MethodPtr *, bool);

void ItemMenu_LoadPack(ItemMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_itemmenu, 0, -1, 0, 0);
        ItemMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            ItemMenu_SetState(((char *)&menu->state), &ItemMenu_LoadAssets_method, false);
        break;
    }
}
