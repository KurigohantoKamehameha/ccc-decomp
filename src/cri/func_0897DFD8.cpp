/* 0x0897DFD8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; int f4; char pad8[0x4]; int fC; int f10; };
extern "C" char D_08A2414C[1];
extern "C" char D_08A24158[1];
extern "C" char D_08A24164[1];
extern "C" char D_08A24170[1];
extern "C" char D_08A2417C[1];
extern "C" int func_08984A78(S1*, void*, int);
extern "C" int func_0897DFD8(S1* p0){ if (p0 == 0) { func_08984A78(p0, (&D_08A2414C), -2); return (-1 + 0); } if (((unsigned int)p0->f0 < 8) == 0) { func_08984A78((S1*)(0 + 0), (&D_08A24158), -2); return (-1 + 0); } if (p0->f4 == 0) { func_08984A78((S1*)(0 + 0), (&D_08A24164), -2); return (-1 + 0); } if (p0->f10 == 0) { func_08984A78((S1*)(0 + 0), (&D_08A24170), -2); return (-1 + 0); } if (p0->fC == 0) { func_08984A78((S1*)(0 + 0), (&D_08A2417C), -2); return (-1 + 0); } return (512 + 0); }
