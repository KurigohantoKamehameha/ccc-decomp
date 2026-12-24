#include "game/actor.h"
Actor;

extern "C" int Actor_ShowGlasses(Actor*, int);
extern "C" int Actor_SetAccessoryFlags(Actor* p0, int p1, int p2){ p0->accessoryFlags = p1; p0->fA14 = p2; if (!((p1 & 0x1) == 0)) { int r1 = Actor_ShowGlasses(p0, 0x1); return r1; } int r0 = Actor_ShowGlasses(p0, 0); return r0; }
