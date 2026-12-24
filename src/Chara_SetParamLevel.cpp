#include "game/actor.h"

extern "C" int Chara_InitParams(Actor*, int, int, int);
extern "C" int Chara_RecalcMaxMp(Actor*, int);
extern "C" int Chara_FillMp(Actor*, int, int);
extern "C" void Chara_SetParamLevel(Actor* p0, int p1){ if (p0->kind == 0) { return; } if (p0->kind == 0x1) { return; } p0->charaId = p1; Chara_InitParams(p0, 0x1, (*(int *)&p0->data), 0x1); Chara_RecalcMaxMp(p0, 0); Chara_FillMp(p0, 0x1, 0); return; }
