/* 0x088C89B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xA0]; int fA0; };
extern "C" S1* D_08A294B0;
extern "C" int func_088C89B0(void){ if (D_08A294B0 == 0) { return 0; } return (D_08A294B0->fA0 & 0x3); }
