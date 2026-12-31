#include "game/ref.h"

struct I { int f[6]; }; struct E { int f0; char p[4]; unsigned char b8, b9; unsigned short hA; char q[4]; struct I info; }; struct T { char p[0x1C]; int f1C; char q[4]; REF(char) f24; char r[6]; unsigned short h2E; unsigned f30; REF(struct E) f34; }; void func_08986900(struct T*, char*, int, struct I*);
int func_08986264(struct T* t, unsigned idx, int i, struct I* out){ struct E* e = &t->f34[i]; if (e->b9 && idx < t->f30) func_08986900(t, t->f24 + t->h2E * idx + e->hA, e->f0, out); else *out = e->info; return 1; }
