#include "game/funcs.h"
#include "game/bpt.h"
extern "C" int g_TaskList;
extern "C" int Task_SetPriority(Bpt*, int);
extern "C" int Task_SetEnabled(Bpt*, int);
extern "C" int Bpt_Init(Bpt* p0){ p0->f48 = 0; p0->f5C = 0; p0->f58 = 0x2; List_PushBack(g_TaskList, (int)(p0)); Task_SetPriority(p0, 0x7); int r2 = Task_SetEnabled(p0, 0); return r2; }
