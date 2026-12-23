#include "game/funcs.h"
extern "C" char D_089B4CE0[];
extern "C" int DeadEnd_SetState(int, void*, int);
extern "C" int DeadEnd_Unload(int p0){ TexBank_Free(0x193); int r1 = DeadEnd_SetState((p0 + 160), (&D_089B4CE0), 0); return r1; }
