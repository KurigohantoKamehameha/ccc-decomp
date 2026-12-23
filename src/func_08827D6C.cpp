#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *); extern "C" int Chara_GetMaxHp(Actor *); extern "C" void func_08826D0C(Actor *, int);
extern "C" void func_08827D6C(Actor *s, unsigned char f){ if (s->charaId != -1 && s->data && !f) func_08826D0C(s, Chara_GetMaxHp(s)); }
