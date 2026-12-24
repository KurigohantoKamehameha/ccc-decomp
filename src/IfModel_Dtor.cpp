#include "game/funcs.h"
#include "game/if_model.h"
extern "C" char IfModel_vtable[1];
extern "C" void *g_IfModel;
extern "C" void IfModel_Unload(struct IfModel *);
extern "C" void IfModel_Dtor(struct IfModel *t, int f){ if (t) { t->vtable = IfModel_vtable; IfModel_Unload(t); g_IfModel = 0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
