#include "game/funcs.h"
#include "game/actor.h"
Actor;

extern "C" char s_hiShape[];
extern "C" void Actor_SetHiShape(Actor* p0, int p1){ p0->hiShapeShown = ((unsigned int)(p1 ^ 0x1) < 1); if (!(p0->hiShapeShown == 0)) { Model_ShowMesh((int)(((char*)p0 + 1008)), (&s_hiShape), 0); } return; }
