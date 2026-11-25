/* 0x088B8848 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { char pad0[0x4]; int f4; };
extern "C" int func_088E4C00(int, int, int);
extern "C" void func_088B8848(S1* p0, int p1){ if (p0->f0 == 0) { return; } func_088E4C00(p0->f0->f4, p1, p0->f0->f4); return; }
