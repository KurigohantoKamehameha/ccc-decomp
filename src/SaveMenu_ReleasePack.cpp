#include "game/funcs.h"
extern "C" char D_089B905C[];
extern "C" char SaveMenu_Finish_method[];
extern "C" int SaveMenu_SetState(int, void*, int);
extern "C" int SaveMenu_ReleasePack(int p0){ Pak_Release((int)((&D_089B905C))); int r1 = SaveMenu_SetState((p0 + 332), (&SaveMenu_Finish_method), 0); return r1; }
