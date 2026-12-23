#include "game/funcs.h"
extern "C" int D_08A29A48;
extern "C" int Task_SetPriority(int, int);
extern "C" int HuntingHud_Start(int p0){ List_PushBack(D_08A29A48, p0); int r1 = Task_SetPriority(p0, 0x7); return r1; }
