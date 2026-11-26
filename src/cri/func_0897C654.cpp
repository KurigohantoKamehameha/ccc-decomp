/* 0x0897C654 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" char D_08A23E88[1];
extern "C" void func_089848EC(int, void*);
extern "C" void func_0897C868(S1*);
extern "C" void func_0897C8E0(S1*);
extern "C" void func_0897C654(S1* p0){ if (((unsigned int)(p0->fC - 1) < 5) != 0) { func_089848EC(1, (&D_08A23E88)); if (p0->fC == 0) { return; } do { func_0897C868(p0); func_0897C8E0(p0); } while (p0->fC != 0); return; } return; }
