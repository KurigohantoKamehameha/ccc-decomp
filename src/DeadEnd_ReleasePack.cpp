#include "game/dead_end.h"

extern "C" char DeadEnd_Finish_method[];
extern "C" int DeadEnd_SetState(void *, void*, int);
extern "C" int DeadEnd_ReleasePack(DeadEnd *p0){ int r0 = DeadEnd_SetState(((char *)&p0->state), (&DeadEnd_Finish_method), 0); return r0; }
