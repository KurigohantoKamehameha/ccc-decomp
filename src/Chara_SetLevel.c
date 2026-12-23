#include "game/actor.h"

struct B { short f0; short f2; short f4; };

int Chara_GetKind(struct Actor *);
void Chara_SetLevel(struct Actor *o, int v){ if (!((struct B *)o->data)) return; switch (Chara_GetKind(o)) { case 0: ((struct B *)o->data)->f2 = v; break; case 1: ((struct B *)o->data)->f4 = v; break; case 2: ((struct B *)o->data)->f4 = v; break; } }
