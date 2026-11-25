/* 0x08841408 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x10]; int f10; };
extern "C" int func_0883DC68(int);
extern "C" int func_0883DB74(int);
extern "C" int func_0883DB0C(int, int);
extern "C" void func_08841408(S1* p0){ if (p0->f10 == 0) { return; } func_0883DC68(p0->f10); func_0883DB74(p0->f10); func_0883DB0C(p0->f10, 0x3); p0->f10 = 0; return; }
