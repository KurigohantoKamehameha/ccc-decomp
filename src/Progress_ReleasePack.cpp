#include "game/progress.h"

extern "C" char Progress_Finish_method[];
extern "C" int Progress_SetState(void *, void*, int);
extern "C" int Progress_ReleasePack(Progress *p0){ int r0 = Progress_SetState(((char *)&p0->state), (&Progress_Finish_method), 0); return r0; }
