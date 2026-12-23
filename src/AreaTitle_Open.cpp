#include "game/funcs.h"
struct T;
extern "C" T *D_08A29428;
extern "C" void AreaTitle_Ctor(T *, int);
extern "C" bool AreaTitle_Open(int a){ if (!D_08A29428 && a >= 0 && a < 0x19) { T *r = 0; T *p = (T *)Mem_New(0x100); if (p) { AreaTitle_Ctor(p, a); r = p; } D_08A29428 = r; } return D_08A29428 != 0; }
