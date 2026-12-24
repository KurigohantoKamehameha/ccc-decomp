extern "C" {
void Pak_Release(int);
}
#include "game/option_menu.h"
extern "C" char s_pack_optionmenu_pak[];
extern "C" char OptionMenu_Finish_method[];
extern "C" int OptionMenu_SetState(void *, void*, int);
extern "C" int OptionMenu_ReleasePack(OptionMenu *p0){ Pak_Release((int)((&s_pack_optionmenu_pak))); int r1 = OptionMenu_SetState(((char *)&p0->state), (&OptionMenu_Finish_method), 0); return r1; }
