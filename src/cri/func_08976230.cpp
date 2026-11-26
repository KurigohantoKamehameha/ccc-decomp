/* 0x08976230 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; };
extern "C" int func_08985294(int);
extern "C" int func_089852B0(int, int, int);
extern "C" int func_089852F8(int, int, int);
extern "C" int func_08976230(S1* p0, int p1, int p2, int p3, int p4){ if (!((((unsigned int)p2 < 1) | ((unsigned int)p3 < 1)) == 0)) { int r3 = func_08985294(p1); p0->f0 = 0; return r3; } int r0 = func_08985294(p1); p0->f0 = r0; func_089852B0(r0, p2, p4); int r2 = func_089852F8(p0->f0, p3, p4); return r2; }
