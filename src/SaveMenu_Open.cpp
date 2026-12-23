#include "game/funcs.h"
struct P2 { int a, b; };
struct T;
extern "C" T *D_08A28D70; extern "C" P2 D_08B65530;
extern "C" void SaveMenu_Ctor(T *, int, int, int);
extern "C" bool SaveMenu_Open(int a, int b, int c){ if (!D_08A28D70) { T *r = 0; T *p = (T *)Mem_New(0x2C0); if (p) { SaveMenu_Ctor(p, a, b, c); r = p; } D_08A28D70 = r; D_08B65530.a = 0; D_08B65530.b = 0; } return D_08A28D70 != 0; }
