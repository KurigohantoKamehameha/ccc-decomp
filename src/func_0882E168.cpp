/* 0x0882E168 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; char pad4C[0x4F8]; float f544; int f548; };
extern "C" void func_0882E168(S1* p0, int p1, float x0){ p0->f544 = x0; p0->f548 = p1; p0->f48 = (p0->f48 | 0x20); }
