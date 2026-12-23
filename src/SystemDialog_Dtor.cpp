#include "game/funcs.h"
#include "game/system_dialog.h"
extern "C" char D_08A2D138[1];
extern "C" int D_08A29B10;
extern "C" void SystemDialog_Dtor(struct SystemDialog *t, int f){ if (t) { t->vtable = (void *)D_08A2D138; D_08A29B10 = 0; t->saveDialog = (void *)0; t->msgDialog = (void *)0; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
