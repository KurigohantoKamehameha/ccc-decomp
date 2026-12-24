#include "game/funcs.h"
struct T { void *f0; };
extern "C" char CharaRotationList_vtable[1];
extern "C" char D_08A2D460[1];
extern "C" void CharaRotationList_Clear(void *);
extern "C" void CharaRotationList_Dtor(struct T *t, int f){ if (t) { t->f0 = (void *)CharaRotationList_vtable; CharaRotationList_Clear(t); t->f0 = (void *)D_08A2D460; if (f & 1) Mem_Free(t); } }
