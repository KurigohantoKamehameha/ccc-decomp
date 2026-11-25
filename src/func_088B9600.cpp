/* 0x088B9600 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" int func_088B95F0(S1*, int, int);
extern "C" void func_088B9600(S1* p0){ if (!((p0->f28 < 14) != 0)) { func_088B95F0(p0, (p0->f28 + 1), (p0->f28 < 14)); return; } p0->f28 = (-(p0->f28 + 1)); return; }
