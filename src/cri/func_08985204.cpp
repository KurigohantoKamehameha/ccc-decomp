/* 0x08985204 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; };
extern "C" void func_0898748C(int, int, void*);
extern "C" void func_08985204(int p0, int p1, S1* p2){ int l0; func_0898748C(p0, p1, (&l0)); if (l0 < 0) { p2->f0 = -1; return; } p2->f0 = (l0 + 256); return; }
