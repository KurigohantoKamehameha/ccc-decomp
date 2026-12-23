#include "game/dungeon_menu.h"

struct S2;

struct S2 { int f0; int f4; char pad8[0x1C]; int f24; char pad28[0x8]; int f30; };
extern "C" S2* Item_GetOwnedInCategory(int, int, int);
extern "C" int DungeonMenu_IsItemBlocked(DungeonMenu*, int, int);
extern "C" int DungeonMenu_CanApplyEffect(DungeonMenu*, int, int);
extern "C" int DungeonMenu_CanUseItem(DungeonMenu* p0){ S2* r0 = Item_GetOwnedInCategory(p0->itemRow, 0x1, 0); if (r0 == 0) { return 0; } int r1 = DungeonMenu_IsItemBlocked(p0, r0->f0, r0->f4); if (r1 != 0) { return 0; } int r2 = DungeonMenu_CanApplyEffect(p0, r0->f30, r0->f24); return r2; }
