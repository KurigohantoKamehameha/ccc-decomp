#include "game/save.h"
struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int Actor_FindById(int);
extern "C" int func_08813554(int);
extern "C" int MyRoom_HasOtherCostume(void){ int r0 = Actor_FindById(g_Save.f8); if (r0 == 0) { return 0; } int r1 = func_08813554(r0); return r1; }
