#include "game/unsized.h"
struct S1;
struct S1 { int f0[1]; };
extern "C" S1 D_08AF1510;
extern "C" char D_08A24104[UNSIZED];
extern "C" int func_08984930(int, void*, int, int);
extern "C" int func_0897DDDC(int p0){ if ((p0 < 8) == 0) { func_08984930(0, (&D_08A24104), p0, 7); return 0; } return (D_08AF1510.f0[p0] != 0); }
