#include "game/save_menu.h"
#include "game/pak_funcs.h"
#include "game/save_menu_funcs.h"
extern "C" char s_pack_savemenu_pak[];
extern "C" char SaveMenu_Finish_method[];
extern "C" int SaveMenu_SetState(void *, void *, int);

int SaveMenu_ReleasePack(SaveMenu *menu)
{
    Pak_Release((int)((&s_pack_savemenu_pak)));
    int result = SaveMenu_SetState(((char *)&menu->state), (&SaveMenu_Finish_method), 0);
    return result;
}
