#include "game/funcs.h"
extern "C" int g_TaskList;
extern "C" int Task_SetPriority(int, int);
extern "C" int GameCamera_Reset(int);
extern "C" int GameCamera_Register(int p0){ List_PushBack(g_TaskList, p0); Task_SetPriority(p0, 0x1); int r2 = GameCamera_Reset(p0); return r2; }
