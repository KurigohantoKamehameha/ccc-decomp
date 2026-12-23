#include "game/funcs.h"
extern "C" int g_TaskList;
extern "C" int Task_SetPriority(int, int);
extern "C" int func_088940F0(int p0){ List_PushBack(g_TaskList, p0); int r1 = Task_SetPriority(p0, 0x7); return r1; }
