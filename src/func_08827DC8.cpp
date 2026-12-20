#include "game/actor.h"
struct P { char pad[0x22]; short h22; char p24[4]; short h28; char p2a[8]; short h32; char p34[4]; short h38; };

extern "C" int Chara_GetKind(Actor *); extern "C" int Chara_GetHp(Actor *); extern "C" void func_088271B0(Actor *, int);
extern "C" void func_08827DC8(Actor *s, unsigned char f){ if (s->f1B90 != -1 && s->data && !f) func_088271B0(s, Chara_GetHp(s)); }
