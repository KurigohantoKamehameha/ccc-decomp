#include "game/funcs.h"
extern "C" int D_08A29A48;
extern "C" int Task_SetPriority(int, int);
extern "C" int func_0882BF14(int);
extern "C" int func_0882BED0(int p0){ List_PushBack(D_08A29A48, p0); Task_SetPriority(p0, 0x1); int r2 = func_0882BF14(p0); return r2; }
