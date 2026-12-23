#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *); extern "C" int Chara_GetHp(Actor *); extern "C" void func_088271B0(Actor *, int);
extern "C" void func_08827DC8(Actor *s, unsigned char f){ if (s->charaId != -1 && s->data && !f) func_088271B0(s, Chara_GetHp(s)); }
