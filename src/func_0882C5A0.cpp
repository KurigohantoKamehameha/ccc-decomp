/* 0x0882C5A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; char pad4C[0x504]; float f550; int f554; };
extern "C" void func_0882C5A0(S1* p0, int p1, float x0){ p0->f550 = x0; p0->f554 = p1; p0->f48 = (p0->f48 | 0x20); }
