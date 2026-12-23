#include "game/funcs.h"
#include "game/model.h"
struct Ent { int a, b, c; void *fC; };
struct C { char pad[0x18]; int n; };

extern "C" void Model_FreeBoneTweens(Model *s){ if (((Ent *)s->parts)) { if (((C *)s->data)) { for (int i = 0; i < ((C *)s->data)->n; i++) { if (((Ent *)s->parts)[i].fC) { Mem_Free(((Ent *)s->parts)[i].fC); ((Ent *)s->parts)[i].fC = 0; } } } s->flags &= ~0x200; } }
