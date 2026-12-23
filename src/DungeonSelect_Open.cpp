#include "game/funcs.h"
#include "game/dungeon_select.h"
extern "C" struct DungeonSelect *D_08A294C8;
extern "C" void DungeonSelect_Ctor(struct DungeonSelect *);
extern "C" bool DungeonSelect_Open(void){ if (!D_08A294C8) { struct DungeonSelect *r = 0; struct DungeonSelect *p = (struct DungeonSelect *)Mem_New(0x320); if (p) { DungeonSelect_Ctor(p); r = p; } D_08A294C8 = r; } return D_08A294C8 != 0; }
