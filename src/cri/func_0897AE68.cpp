/* 0x0897AE68 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0xC8]; int fC8; };
extern "C" void func_08985F94(int);
extern "C" void func_0897AE68(S1* p0){ if (p0->fC8 != 0) { do { func_08985F94(10); } while (p0->fC8 != 0); return; } return; }
