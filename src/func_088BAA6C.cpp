/* 0x088BAA6C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x18]; int f18; char pad1C[0x4]; int f20; };
extern "C" void func_088BAA6C(S1* p0){ p0->f18 = 0; p0->f20 = 0x1; }
