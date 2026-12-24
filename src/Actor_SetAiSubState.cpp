#include "game/script.h"

struct S1;
struct S2;
struct S1 { char pad0[0x344]; int f344; int f348; int f34C; char pad350[0x5EC]; S2* f93C; };
struct S2 { int f0[1]; };

extern "C" int Actor_ResetAiDash(S1*);
extern "C" int Actor_ResetAiPause(S1*);
extern "C" int func_0882A5C8(S1*);
extern "C" int Actor_SetAiSubState(S1* p0, int p1){ p0->f34C = p1; p0->f344 = (p0->f344 & -2); Script_PrepareSub((Script *)((char*)p0 + 608), p0->f93C->f0[p0->f348]); Actor_ResetAiDash(p0); Actor_ResetAiPause(p0); int r3 = func_0882A5C8(p0); return r3; }
