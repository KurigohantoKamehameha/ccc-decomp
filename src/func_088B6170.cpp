/* 0x088B6170 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4C]; int f4C; };
extern "C" int func_088B6170(S1* p0){ if (p0->f4C != 0x4) { return 0; } return 0x1; }
