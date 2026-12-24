#include "game/funcs.h"
extern "C" char s_pack_savemenu_pak[];
extern "C" char SaveMenu_Finish_method[];
extern "C" int SaveMenu_SetState(int, void*, int);
extern "C" int SaveMenu_ReleasePack(int p0){ Pak_Release((int)((&s_pack_savemenu_pak))); int r1 = SaveMenu_SetState((p0 + 332), (&SaveMenu_Finish_method), 0); return r1; }
