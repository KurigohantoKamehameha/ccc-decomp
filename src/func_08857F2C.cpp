/* 0x08857F2C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x6E0]; int f6E0; int f6E4; };
extern "C" int func_08857F2C(S1* p0){ if (!(p0->f6E0 != 0)) { if (!(p0->f6E4 == 0)) { if (!(p0->f6E4 != 0x1)) { return -1; } return 0; } return 0x1; } return 0; }
