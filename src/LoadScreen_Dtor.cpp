#include "game/funcs.h"
#include "game/load_screen.h"
extern "C" char LoadScreen_vtable[1];
extern "C" void LoadScreen_Dtor(struct LoadScreen *t, int f){ if (t) { t->vtable = LoadScreen_vtable; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
