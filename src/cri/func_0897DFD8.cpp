#include "game/unsized.h"
struct S1;
struct S1 { int f0; int f4; char pad8[0x4]; int fC; int f10; };
extern "C" char D_08A2414C[UNSIZED];
extern "C" char D_08A24158[UNSIZED];
extern "C" char D_08A24164[UNSIZED];
extern "C" char D_08A24170[UNSIZED];
extern "C" char D_08A2417C[UNSIZED];
extern "C" int func_08984A78(S1*, void*, int);
extern "C" int func_0897DFD8(S1* p0){ if (p0 == 0) { func_08984A78(p0, (&D_08A2414C), -2); return (-1 + 0); } if (((unsigned int)p0->f0 < 8) == 0) { func_08984A78((S1*)(0 + 0), (&D_08A24158), -2); return (-1 + 0); } if (p0->f4 == 0) { func_08984A78((S1*)(0 + 0), (&D_08A24164), -2); return (-1 + 0); } if (p0->f10 == 0) { func_08984A78((S1*)(0 + 0), (&D_08A24170), -2); return (-1 + 0); } if (p0->fC == 0) { func_08984A78((S1*)(0 + 0), (&D_08A2417C), -2); return (-1 + 0); } return (512 + 0); }
