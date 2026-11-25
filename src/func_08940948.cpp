/* 0x08940948 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S2;
struct S1;
struct S2 { float f0; };
struct S1 { char pad0[0x6C]; float f6C; };
extern "C" S1* D_08A27468;
extern "C" float func_08940948(S2* p0){ if (!(D_08A27468 == 0)) { p0->f0 = D_08A27468->f6C; } return p0->f0; }
