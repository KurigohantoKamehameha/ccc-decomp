#include "game/funcs.h"
struct T { void *f0; };
extern "C" char LookAt_vtable[1];
extern "C" char D_08A2D478[1];
extern "C" void MotionKeys_Dtor(void *, int);
extern "C" void LookAt_Dtor(struct T *t, int f){ if (t) { t->f0 = (void *)LookAt_vtable; MotionKeys_Dtor(((char *)t + 0x284), 2); t->f0 = (void *)D_08A2D478; if (f & 1) Mem_Free(t); } }
