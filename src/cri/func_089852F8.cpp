/* 0x089852F8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x8]; int f8; int fC; int f10; };
extern "C" char D_08A25594[1];
extern "C" int func_089848EC(int, void*);
extern "C" void func_089852F8(S1* p0, int p1, int p2){ if (p0->f10 != 0) { func_089848EC(0, (&D_08A25594)); return; } p0->f8 = p1; p0->fC = p2; return; }
