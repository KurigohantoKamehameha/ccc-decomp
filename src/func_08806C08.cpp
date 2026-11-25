/* 0x08806C08 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x84]; int f84; };
extern "C" S1 D_08AF5E18;
extern "C" void func_08806C08(int p0){ D_08AF5E18.f84 = p0; }
