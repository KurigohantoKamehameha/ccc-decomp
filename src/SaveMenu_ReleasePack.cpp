extern "C" {
void Pak_Release(int);
}
#include "game/save_menu.h"
extern "C" char s_pack_savemenu_pak[];
extern "C" char SaveMenu_Finish_method[];
extern "C" int SaveMenu_SetState(void *, void*, int);
extern "C" int SaveMenu_ReleasePack(SaveMenu *p0){ Pak_Release((int)((&s_pack_savemenu_pak))); int r1 = SaveMenu_SetState(((char *)&p0->state), (&SaveMenu_Finish_method), 0); return r1; }
