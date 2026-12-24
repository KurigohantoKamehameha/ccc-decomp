#include "game/funcs.h"
#include "game/actor_motion.h"
extern "C" char LookAt_vtable[1];
extern "C" char D_08A2D478[1];
extern "C" void MotionKeys_Dtor(void *, int);
extern "C" void LookAt_Dtor(struct ActorMotion *t, int f){ if (t) { t->vtable = (void *)LookAt_vtable; MotionKeys_Dtor(((char *)t + 0x284), 2); t->vtable = (void *)D_08A2D478; if (f & 1) Mem_Free(t); } }
