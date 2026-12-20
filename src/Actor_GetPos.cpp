#include "game/actor.h"
Actor;
struct S2;

struct S2 { float f0; float f4; float f8; };
extern "C" S2* Actor_GetPos(Actor* p0, S2* p1){ p1->f0 = p0->pos.x; p1->f4 = p0->pos.y; p1->f8 = p0->pos.z; return p1; }
