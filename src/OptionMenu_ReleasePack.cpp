extern "C" {
void Pak_Release(int);
}
#include "game/option_menu.h"
extern "C" char s_pack_optionmenu_pak[];
extern "C" char OptionMenu_Finish_method[];
extern "C" int OptionMenu_SetState(void *, void *, int);

extern "C" int OptionMenu_ReleasePack(OptionMenu *menu)
{
    Pak_Release((int)((&s_pack_optionmenu_pak)));
    int result = OptionMenu_SetState(((char *)&menu->state), (&OptionMenu_Finish_method), 0);
    return result;
}
