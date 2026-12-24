#include "game/funcs.h"
extern "C" char D_089BB0F4[];
extern "C" char StatusMenu_Finish_method[];
extern "C" int StatusMenu_SetState(int, void*, int);
extern "C" int StatusMenu_ReleasePack(int p0){ Pak_Release((int)((&D_089BB0F4))); int r1 = StatusMenu_SetState((p0 + 3980), (&StatusMenu_Finish_method), 0); return r1; }
