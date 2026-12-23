#include "game/funcs.h"
extern "C" char D_089B87F4[];
extern "C" char D_089B8660[];
extern "C" int OptionMenu_SetState(int, void*, int);
extern "C" int OptionMenu_ReleasePack(int p0){ Pak_Release((int)((&D_089B87F4))); int r1 = OptionMenu_SetState((p0 + 2140), (&D_089B8660), 0); return r1; }
