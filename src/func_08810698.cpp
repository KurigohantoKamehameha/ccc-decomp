#include "game/funcs.h"
struct T { void *f0; };
extern "C" char D_08A2C4B0[1];
extern "C" char D_08A2D478[1];
extern "C" void MotionKeys_Dtor(void *, int);
extern "C" void func_08810698(struct T *t, int f){ if (t) { t->f0 = (void *)D_08A2C4B0; MotionKeys_Dtor(((char *)t + 0x284), 2); t->f0 = (void *)D_08A2D478; if (f & 1) Mem_Free(t); } }
