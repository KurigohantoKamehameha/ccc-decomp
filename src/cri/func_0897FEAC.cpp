/* 0x0897FEAC — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" char D_08A247A0[1];
extern "C" void func_089848EC(int, void*);
extern "C" void func_08980050(S1*);
extern "C" void func_0898005C(S1*);
extern "C" void func_0897FEAC(S1* p0){ if (((unsigned int)(p0->f8 - 1) < 5) != 0) { func_089848EC(1, (&D_08A247A0)); if (p0->f8 == 0) { return; } do { func_08980050(p0); func_0898005C(p0); } while (p0->f8 != 0); return; } return; }
