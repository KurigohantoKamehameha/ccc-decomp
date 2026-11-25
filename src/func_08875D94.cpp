/* 0x08875D94 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8FC]; int f8FC; };
extern "C" int func_08875D94(S1* p0){ if ((p0->f8FC < 9) != 0) { return 0; } if ((p0->f8FC < 14) == 0) { return 0; } return 0x1; }
