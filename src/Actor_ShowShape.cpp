#include "game/actor.h"

extern "C" int Model_ShowMesh(int, int, int, int);
extern "C" void Actor_ShowShape(Actor *p0, int p1, int p2){ if (p1 == 0) { return; } Model_ShowMesh(((int)&p0->resource), p1, ((p2 != 0) & 0xFF), ((int)&p0->resource)); return; }
