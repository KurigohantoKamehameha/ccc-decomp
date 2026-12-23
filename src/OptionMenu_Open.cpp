#include "game/funcs.h"
struct P2 { int a, b; };
struct T;
extern "C" T *D_08A28C88; extern "C" P2 D_08B654F8;
extern "C" void OptionMenu_Ctor(T *, int);
extern "C" bool OptionMenu_Open(int a){ if (!D_08A28C88) { T *r = 0; T *p = (T *)Mem_New(0x900); if (p) { OptionMenu_Ctor(p, a); r = p; } D_08A28C88 = r; D_08B654F8.a = 0; D_08B654F8.b = 0; } return D_08A28C88 != 0; }
