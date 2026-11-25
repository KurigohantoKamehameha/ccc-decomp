/* 0x088B887C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { char pad0[0x4]; int f4; };
extern "C" int func_088E4C3C(int);
extern "C" void func_088B887C(S1* p0){ if (p0->f0 == 0) { return; } func_088E4C3C(p0->f0->f4); return; }
