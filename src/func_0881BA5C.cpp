/* 0x0881BA5C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1BE0]; unsigned short f1BE0; };
extern "C" void func_0881BA5C(S1* p0){ if (p0->f1BE0 <= 0) { return; } p0->f1BE0 = (p0->f1BE0 - 1); if (p0->f1BE0 > 0) { return; } p0->f1BE0 = 0; return; }
