/* 0x088B6D34 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_088E5DB4(int, int);
extern "C" void func_088B6D34(S1* p0){ if (p0->f0 == 0) { return; } func_088E5DB4(p0->f0, -1); return; }
