/* 0x088B6C24 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { int f0; };
extern "C" int func_088B6C24(S1* p0){ if (p0->f0 == 0) { return 0; } if ((p0->f0->f0 & 0x2) != 0) { return 0; } return 0x1; }
