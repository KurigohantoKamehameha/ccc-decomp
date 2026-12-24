#include "game/script.h"
#include "game/actor.h"
struct S2;

struct S2 { int f0[1]; };

extern "C" int Actor_ResetAiDash(Actor*);
extern "C" int Actor_ResetAiPause(Actor*);
extern "C" int func_0882A5C8(Actor*);
extern "C" int Actor_SetAiSubState(Actor* p0, int p1){ p0->f34C = p1; p0->aiFlags = (p0->aiFlags & -2); Script_PrepareSub((Script *)((char*)p0 + 608), ((S2 *)p0->f93C)->f0[p0->f348]); Actor_ResetAiDash(p0); Actor_ResetAiPause(p0); int r3 = func_0882A5C8(p0); return r3; }
