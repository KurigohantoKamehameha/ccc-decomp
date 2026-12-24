#include "game/funcs.h"
extern "C" char s_pack_itemmenu_pak[];
extern "C" char ItemMenu_Finish_method[];
extern "C" int ItemMenu_SetState(int, void*, int);
extern "C" int ItemMenu_ReleasePack(int p0){ Pak_Release((int)((&s_pack_itemmenu_pak))); int r1 = ItemMenu_SetState((p0 + 2700), (&ItemMenu_Finish_method), 0); return r1; }
