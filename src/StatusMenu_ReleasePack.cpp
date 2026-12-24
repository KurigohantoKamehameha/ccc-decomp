#include "game/funcs.h"
extern "C" char s_pack_statusmenu_pak[];
extern "C" char StatusMenu_Finish_method[];
extern "C" int StatusMenu_SetState(int, void*, int);
extern "C" int StatusMenu_ReleasePack(int p0){ Pak_Release((int)((&s_pack_statusmenu_pak))); int r1 = StatusMenu_SetState((p0 + 3980), (&StatusMenu_Finish_method), 0); return r1; }
