#include "game/actor.h"

extern "C" void func_08954C00(ActorEffect *);
inline bool Ready(ActorEffect *p) { return p->f0 && p->f4 && p->f8; }
extern "C" void func_0880BC10(Actor *o){ for (int i = 0; i < 8; i++) { if (o->effects[i]) { if (Ready(o->effects[i])) func_08954C00(o->effects[i]); o->effects[i] = 0; } } }
