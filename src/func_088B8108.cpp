/* 0x088B8108 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { char pad0[0x4]; int f4; };
extern "C" int func_088E4CD4(int, int, int, int);
extern "C" void func_088B8108(S1* p0, int p1, int p2){ if (p1 < 0) { return; } if (p0->f0 == 0) { return; } func_088E4CD4(p0->f0->f4, p1, p2, p2); return; }
