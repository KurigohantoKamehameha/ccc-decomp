#include "game/actor.h"
Actor;

extern "C" char D_089A826C[];
extern "C" int Model_ShowShape(void*, void*, int);
extern "C" void Actor_SetHiShape(Actor* p0, int p1){ p0->fA18 = ((unsigned int)(p1 ^ 0x1) < 1); if (!(p0->fA18 == 0)) { Model_ShowShape(((char*)p0 + 1008), (&D_089A826C), 0); } return; }
