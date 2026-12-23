#include "game/pad.h"
struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" int Se_Play(int, int);
extern "C" int MenuInput_IsCirclePressed(int p0){ if ((((unsigned int)g_Pad.btn[9].pressed < 1) & 0xFF) == 0) { return 0; } Se_Play(p0, (((unsigned int)g_Pad.btn[9].pressed < 1) & 0xFF)); return 0x1; }
