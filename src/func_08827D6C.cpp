#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *); extern "C" int Chara_GetMaxHp(Actor *); extern "C" void Chara_SetHp(Actor *, int);
extern "C" void func_08827D6C(Actor *s, unsigned char f){ if (s->charaId != -1 && s->data && !f) Chara_SetHp(s, Chara_GetMaxHp(s)); }
