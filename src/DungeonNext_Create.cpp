#include "game/funcs.h"
struct T { char b[0xD0]; };
extern "C" struct T *g_DungeonNext;
extern "C" void DungeonNext_Ctor(struct T *);
extern "C" bool DungeonNext_Create(void){ if (!g_DungeonNext) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0xD0); if (p) { DungeonNext_Ctor(p); r = p; } g_DungeonNext = r; } return g_DungeonNext != 0; }
