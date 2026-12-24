#include "game/dead_end.h"

extern "C" char DeadEnd_UpdateMain_method[];
extern "C" int DeadEnd_IsState(void *, void*);
extern "C" int Surface_Draw(void *);
extern "C" void DeadEnd_Draw(DeadEnd *p0){ int r0 = DeadEnd_IsState(((char *)&p0->state), (&DeadEnd_UpdateMain_method)); if (r0 == 0) { return; } Surface_Draw(((char *)&p0->image)); return; }
