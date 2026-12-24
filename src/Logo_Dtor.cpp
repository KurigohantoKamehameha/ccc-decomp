#include "game/funcs.h"
#include "game/protos.h"
#include "game/logo.h"
extern "C" char Logo_vtable[1];
extern "C" void Logo_Dtor(struct Logo *t, int f){ if (t) { t->vtable = Logo_vtable; Surface_Dtor(t->f50, 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
