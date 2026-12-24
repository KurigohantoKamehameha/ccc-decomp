extern "C" {
void Pak_Release(int);
}
#include "game/status_menu.h"
extern "C" char s_pack_statusmenu_pak[];
extern "C" char StatusMenu_Finish_method[];
extern "C" int StatusMenu_SetState(void *, void*, int);
extern "C" int StatusMenu_ReleasePack(StatusMenu *p0){ Pak_Release((int)((&s_pack_statusmenu_pak))); int r1 = StatusMenu_SetState(((char *)&p0->state), (&StatusMenu_Finish_method), 0); return r1; }
