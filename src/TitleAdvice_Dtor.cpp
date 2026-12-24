#include "game/funcs.h"
#include "game/title_advice.h"
extern "C" char TitleAdvice_vtable[1];
extern "C" void *g_TitleAdvice;
extern "C" void Advice_Unload(struct TitleAdvice *);
extern "C" void TitleAdvice_Dtor(struct TitleAdvice *t, int f){ if (t) { t->vtable = TitleAdvice_vtable; Advice_Unload(t); g_TitleAdvice = 0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
