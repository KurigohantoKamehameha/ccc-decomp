#include "game/funcs.h"
extern "C" int g_TaskList;
extern "C" int Task_SetPriority(int, int);
extern "C" int func_0882BF14(int);
extern "C" int func_0882BED0(int p0){ List_PushBack(g_TaskList, p0); Task_SetPriority(p0, 0x1); int r2 = func_0882BF14(p0); return r2; }
