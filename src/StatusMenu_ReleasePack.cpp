#include "game/status_menu.h"
#include "game/pak_funcs.h"
#include "game/status_menu_funcs.h"
extern "C" char s_pack_statusmenu_pak[];
extern "C" char StatusMenu_Finish_method[];
extern "C" int StatusMenu_SetState(void *, void *, int);

int StatusMenu_ReleasePack(StatusMenu *menu)
{
    Pak_Release((int)((&s_pack_statusmenu_pak)));
    int result = StatusMenu_SetState(((char *)&menu->state), (&StatusMenu_Finish_method), 0);
    return result;
}
