#include "game/funcs.h"
#include "game/dead_end.h"
extern "C" char DeadEnd_ReleasePack_method[];
extern "C" int DeadEnd_SetState(void *, void*, int);
extern "C" int DeadEnd_Unload(DeadEnd *p0){ TexBank_Free(0x193); int r1 = DeadEnd_SetState(((char *)&p0->state), (&DeadEnd_ReleasePack_method), 0); return r1; }
