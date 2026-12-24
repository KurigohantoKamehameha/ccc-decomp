#include "game/name_entry.h"

struct PMF { int a; int b; };

extern "C" void NameEntry_RestoreState(struct NameEntry *s){ struct PMF t = (*(struct PMF *)&s->f0); (*(struct PMF *)&s->f0) = (*(struct PMF *)&s->f8); (*(struct PMF *)&s->f8) = t; s->f10 = 0; }
