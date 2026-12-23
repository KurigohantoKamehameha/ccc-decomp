#include "game/binder.h"

extern "C" Binder* Binder_Get(void);
extern "C" int criFsBinder_Unbind(int);
extern "C" int Binder_Unbind(void){ Binder* g = Binder_Get(); int r = 0; if (g->fC) { r = criFsBinder_Unbind(g->fC); if (!r) { g->fC = 0; g->f14 = 0; g->f20 = 0; } } return r; }
