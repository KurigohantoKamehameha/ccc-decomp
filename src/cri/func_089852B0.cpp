/* 0x089852B0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; int f4; char pad8[0x8]; int f10; };
extern "C" char D_08A2554C[1];
extern "C" int func_089848EC(int, void*);
extern "C" void func_089852B0(S1* p0, int p1, int p2){ if (p0->f10 != 0) { func_089848EC(0, (&D_08A2554C)); return; } p0->f0 = p1; p0->f4 = p2; return; }
