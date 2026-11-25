/* 0x0887AD58 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x50]; int f50; };
extern "C" S1* D_08A289A8;
extern "C" int func_0887AD58(void){ if (D_08A289A8 == 0) { return 0; } return (D_08A289A8->f50 & 0x1); }
