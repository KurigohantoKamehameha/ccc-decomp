extern "C" {
void Pak_Release(int);
}
#include "game/item_menu.h"
extern "C" char s_pack_itemmenu_pak[];
extern "C" char ItemMenu_Finish_method[];
extern "C" int ItemMenu_SetState(void *, void *, int);

extern "C" int ItemMenu_ReleasePack(ItemMenu *menu)
{
    Pak_Release((int)((&s_pack_itemmenu_pak)));
    int result = ItemMenu_SetState(((char *)&menu->state), (&ItemMenu_Finish_method), 0);
    return result;
}
