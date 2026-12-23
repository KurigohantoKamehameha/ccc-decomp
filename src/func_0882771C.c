#include "game/actor.h"

struct B { short f0; short f2; };

int Chara_GetKind(struct Actor *);
int func_0882771C(struct Actor *o){ int r = 0x22; if (o->data) { switch (Chara_GetKind(o)) { case 0: r = 0x1F; break; case 1: r = ((struct B *)o->data)->f2; break; case 2: r = ((struct B *)o->data)->f2; break; } } return r; }
