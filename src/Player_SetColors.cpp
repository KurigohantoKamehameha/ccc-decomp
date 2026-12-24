#include "game/save.h"
struct S1;
struct S1 { char pad0[0x1C]; short f1C; short f1E; };
extern "C" char s_player[];
extern "C" int Actor_FindByName(void*);
extern "C" int Actor_SetColorIds(int, int, int);
extern "C" void Player_SetColors(int p0, int p1){ int r0 = Actor_FindByName((&s_player)); if (!(r0 == 0)) { Actor_SetColorIds(r0, p0, p1); } g_Save.glassColor = p0; g_Save.legColor = p1; return; }
