/* 0x08805B58 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" S1 D_08B5D228;
extern "C" void func_08805B58(int p0){ D_08B5D228.f28 = p0; }
