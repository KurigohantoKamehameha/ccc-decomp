#include "game/funcs.h"
#include "game/protos.h"
extern "C" void* D_08B6C46C;
extern "C" char D_08B6C460[];
extern "C" int D_08B6C470;
extern "C" void* FixedPool_New(int, int);
extern "C" void func_0897AA14(int*);
extern "C" void func_0897C4D0(int, int);
extern "C" void FileTask_InitQueue(void){ D_08B6C46C = FixedPool_New(0x70, 0x20); DList_Init(D_08B6C460); func_0897AA14(&D_08B6C470); func_0897C4D0(D_08B6C470, 2); }
