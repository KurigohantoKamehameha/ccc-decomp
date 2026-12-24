#include "game/dead_end.h"

extern "C" char DeadEnd_LoadAssets_method[];
extern "C" int DeadEnd_SetState(void *, void*, int);
extern "C" int DeadEnd_LoadPack(DeadEnd *p0){ int r0 = DeadEnd_SetState(((char *)&p0->state), (&DeadEnd_LoadAssets_method), 0); return r0; }
