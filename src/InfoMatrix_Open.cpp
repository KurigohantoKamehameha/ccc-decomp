#include "game/funcs.h"
struct T;
extern "C" struct T *D_08B64FA4;
extern "C" bool InfoMatrix_Open(int a, int b){  if (!D_08B64FA4) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x6260); if (p) { InfoMatrix_Init(p, a, b); r = p; } D_08B64FA4 = r;  } return D_08B64FA4 != 0; }
