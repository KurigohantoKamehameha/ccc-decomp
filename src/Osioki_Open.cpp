#include "game/funcs.h"
struct T;
extern "C" T *D_08B65510; extern "C" int D_08A28D20;
extern "C" void Osioki_Ctor(T *, int); extern "C" int Osioki_IsValidStage(int);
extern "C" bool Osioki_Open(int a){ if (!D_08B65510 && Osioki_IsValidStage(a)) { T *r = 0; T *p = (T *)Mem_New(0x940); if (p) { Osioki_Ctor(p, a); r = p; } D_08B65510 = r; D_08A28D20 = -1; } return D_08B65510 != 0; }
