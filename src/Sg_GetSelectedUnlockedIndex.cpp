#include "game/sg.h"

struct K { int k; };

extern "C" int Sg_IsUnlocked(Sg *, int);
extern "C" int Sg_GetSelectedUnlockedIndex(Sg *s){ K *p = ((K *)&s->params); unsigned k = p->k; if ((int)k < 0) return 9; unsigned n = 0; for (int i = 0; i < 9; i++) { if (Sg_IsUnlocked(s, i)) { if (n == k) return i; n++; } } return 9; }
