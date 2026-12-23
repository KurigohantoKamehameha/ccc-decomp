#include "game/funcs.h"
#include "game/protos.h"
extern "C" void* g_FileTaskPool;
extern "C" char g_FileTaskList[];
extern "C" int D_08B6C470;
extern "C" void* FixedPool_New(int, int);
extern "C" void func_0897AA14(int*);
extern "C" void func_0897C4D0(int, int);
extern "C" void FileTask_InitQueue(void){ g_FileTaskPool = FixedPool_New(0x70, 0x20); DList_Init(g_FileTaskList); func_0897AA14(&D_08B6C470); func_0897C4D0(D_08B6C470, 2); }
