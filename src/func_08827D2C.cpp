#include "game/actor.h"

struct P { int a; int b; };
extern "C" void func_08823F58(struct P *, unsigned char);
extern "C" void func_08827D2C(Actor *s, unsigned char f){ if (s->charaId != -1) { struct P p; p.a = (int)s->data; p.b = s->charaId; func_08823F58(&p, f); } }
