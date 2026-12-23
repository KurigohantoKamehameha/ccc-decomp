#include "game/funcs.h"
struct T { char b[0x320]; };
extern "C" struct T *D_08A294C8;
extern "C" void DungeonSelect_Ctor(struct T *);
extern "C" bool DungeonSelect_Open(void){ if (!D_08A294C8) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x320); if (p) { DungeonSelect_Ctor(p); r = p; } D_08A294C8 = r; } return D_08A294C8 != 0; }
