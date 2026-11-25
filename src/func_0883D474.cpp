/* 0x0883D474 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x3AC]; unsigned char f3AC; };
extern "C" char D_089B0918[];
extern "C" int func_0890DA38();
extern "C" int func_0890CAE4(void*, int, int);
extern "C" int func_089565E8(int, int, int);
extern "C" int func_0883CB68();
extern "C" int func_08872C54();
extern "C" int func_08872C28();
extern "C" void func_0883D474(S1* p0){ int r0 = func_0890DA38(); if (!(r0 != 0)) { int r1 = func_0890CAE4((&D_089B0918), 0, 0); if (!(r1 == 0)) { func_089565E8(r1, 0, 0); } func_0883CB68(); func_08872C54(); func_08872C28(); p0->f3AC = 0x1; } return; }
