/* 0x088BA2D0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_088BA304(int, int, int);
extern "C" void func_088BA2D0(S1* p0, int p1){ if (p0 == 0) { return; } func_088BA304(p0->f4, p1, p0->f4); return; }
