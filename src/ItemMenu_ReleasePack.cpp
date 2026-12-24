#include "game/funcs.h"
extern "C" char D_089B74E8[];
extern "C" char ItemMenu_Finish_method[];
extern "C" int ItemMenu_SetState(int, void*, int);
extern "C" int ItemMenu_ReleasePack(int p0){ Pak_Release((int)((&D_089B74E8))); int r1 = ItemMenu_SetState((p0 + 2700), (&ItemMenu_Finish_method), 0); return r1; }
