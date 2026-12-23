#include "game/funcs.h"
extern "C" int Area_GetSaveIndex(void *);
extern "C" void func_08806260(void *a, int b, int c){ Flag_Set(Area_GetSaveIndex(a) + b + 0x115D, c); }
