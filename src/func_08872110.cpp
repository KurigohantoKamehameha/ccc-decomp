#include "game/funcs.h"
struct S1;
struct S1 { char pad0[0x48]; int f48; char pad4C[0xC]; int f58; int f5C; };
extern "C" int g_TaskList;
extern "C" int Task_SetPriority(S1*, int);
extern "C" int Task_SetEnabled(S1*, int);
extern "C" int func_08872110(S1* p0){ p0->f48 = 0; p0->f5C = 0; p0->f58 = 0x2; List_PushBack(g_TaskList, (int)(p0)); Task_SetPriority(p0, 0x7); int r2 = Task_SetEnabled(p0, 0); return r2; }
