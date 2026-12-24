#include "game/save.h"
struct S1;
struct S1 { char pad0[0xCCE]; short fCCE; short fCD0; };
extern "C" int Equip_Find(int, int);
extern "C" int Equip_GetSlot0(void){ int r0 = Equip_Find(g_Save.equip0Category, g_Save.equip0Id); return r0; }
