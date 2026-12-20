#include "game/funcs.h"
struct T;
extern "C" T *D_08A29620;
extern "C" void Poem_Ctor(T *, int);
extern "C" void func_088D4594(int a){ if (!D_08A29620 && a >= 0 && a < 9) { T *r = 0; T *p = (T *)Mem_New(0x170); if (p) { Poem_Ctor(p, a); r = p; } D_08A29620 = r; } }
