#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *); extern "C" int Chara_GetMaxMp(Actor *); extern "C" void Chara_SetMp(Actor *, int);
extern "C" void Chara_FillMp(Actor *s, unsigned char f){ if (s->charaId != -1 && s->data && !f) Chara_SetMp(s, Chara_GetMaxMp(s)); }
