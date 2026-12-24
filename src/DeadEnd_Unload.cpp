#include "game/funcs.h"
extern "C" char DeadEnd_ReleasePack_method[];
extern "C" int DeadEnd_SetState(int, void*, int);
extern "C" int DeadEnd_Unload(int p0){ TexBank_Free(0x193); int r1 = DeadEnd_SetState((p0 + 160), (&DeadEnd_ReleasePack_method), 0); return r1; }
