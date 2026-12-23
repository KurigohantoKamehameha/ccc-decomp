#include "game/save.h"
struct S1;
struct S1 { char pad0[0x1C]; short f1C; short f1E; };
extern "C" char D_089A7B34[];
extern "C" int Actor_FindByName(void*);
extern "C" int Actor_SetColorIds(int, int, int);
extern "C" void Player_SetColors(int p0, int p1){ int r0 = Actor_FindByName((&D_089A7B34)); if (!(r0 == 0)) { Actor_SetColorIds(r0, p0, p1); } g_Save.f1C = p0; g_Save.f1E = p1; return; }
