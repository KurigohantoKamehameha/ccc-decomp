#include "game/addr.h"
struct S1;
struct S1 { int f0[1]; };
extern "C" S1 D_08AF14AC;
extern "C" Addr func_0897A4AC(int p0){ if (((unsigned int)p0 < 11) == 0) { return 0; } return D_08AF14AC.f0[p0]; }
