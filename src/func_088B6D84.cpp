/* 0x088B6D84 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { char pad0[0x24]; int f24; };
extern "C" void func_088B6D84(S1* p0, int p1){ if (p0->f0 != 0) { p0->f0->f24 = p1; } else {  } return; }
