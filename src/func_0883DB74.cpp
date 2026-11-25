/* 0x0883DB74 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_088DE510(int);
extern "C" void func_0883DB74(S1* p0){ if (p0->f0 == 0) { return; } func_088DE510(p0->f0); p0->f0 = 0; return; }
