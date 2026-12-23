#include "game/funcs.h"
#include "game/model.h"
struct Ent { int a, b; void *fC; int c; };
struct C { char pad[0x10]; int n; };

extern "C" void Model_FreeMaterialTweens(Model *s){ if (((Ent *)s->materials)) { if (((C *)s->data)) { for (int i = 0; i < ((C *)s->data)->n; i++) { if (((Ent *)s->materials)[i].fC) { Mem_Free(((Ent *)s->materials)[i].fC); ((Ent *)s->materials)[i].fC = 0; } } } s->flags &= ~0x400; } }
