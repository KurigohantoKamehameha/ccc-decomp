#include "game/progress.h"

extern "C" char Progress_LoadAssets_method[];
extern "C" int Progress_SetState(void *, void*, int);
extern "C" int Progress_LoadPack(Progress *p0){ int r0 = Progress_SetState(((char *)&p0->state), (&Progress_LoadAssets_method), 0); return r0; }
