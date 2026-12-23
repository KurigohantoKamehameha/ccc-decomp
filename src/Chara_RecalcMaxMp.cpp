#include "game/actor.h"

struct P { int a; int b; };
extern "C" void MasterParam_CalcMaxMp(struct P *, unsigned char);
extern "C" void Chara_RecalcMaxMp(Actor *s, unsigned char f){ if (s->charaId != -1) { struct P p; p.a = (int)s->data; p.b = s->charaId; MasterParam_CalcMaxMp(&p, f); } }
