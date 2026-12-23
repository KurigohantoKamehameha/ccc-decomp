#include "game/funcs.h"
struct C { char pad[0x44]; void* vt; };
extern "C" void Task_SetPriority(C*, int);
extern "C" char D_08A2D4B0[];
extern "C" void* D_08A29A48;
extern "C" C* D_08A29830;
extern "C" void PrimTask_Create(void){ C* r = 0; C* p = (C*)Mem_New(0x48); if (p) { List_Init(p, 0); p->vt = D_08A2D4B0; List_PushBack((int)(D_08A29A48), (int)(p)); Task_SetPriority(p, 4); r = p; } D_08A29830 = r; }
