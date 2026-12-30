#include "game/unsized.h"
struct S1;
struct S1 { int f0; int f4; };
extern "C" char D_08A24954[UNSIZED];
extern "C" int func_089848EC(int, void*);
extern "C" int func_0898114C(S1* p0){ if (p0->f0 == 0) { func_089848EC(0, (&D_08A24954)); return 0; } return p0->f4; }
