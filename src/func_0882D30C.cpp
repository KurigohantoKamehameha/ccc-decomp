/* 0x0882D30C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4D0]; int f4D0; char pad4D4[0x8]; unsigned char f4DC; };
extern "C" void func_0882D30C(S1* p0){ p0->f4DC = 0; p0->f4D0 = 0; }
