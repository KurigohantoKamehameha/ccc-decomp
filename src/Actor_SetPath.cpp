#include "game/actor.h"

extern "C" int Field_FindPoint(int);
extern "C" int Actor_SetPath(Actor* p0, int p1){ p0->pathFrom = 0; p0->pathTo = -1; int r0 = Field_FindPoint(p1); p0->pathId = r0; p0->aiFlags = (p0->aiFlags & -5); return r0; }
