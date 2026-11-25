/* 0x08940928 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S2;
struct S1;
struct S2 { float f0; };
struct S1 { char pad0[0x68]; float f68; };
extern "C" S1* D_08A27468;
extern "C" float func_08940928(S2* p0){ if (!(D_08A27468 == 0)) { p0->f0 = D_08A27468->f68; } return p0->f0; }
