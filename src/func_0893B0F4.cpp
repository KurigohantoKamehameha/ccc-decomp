/* 0x0893B0F4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; char pad35[0x1B]; int f50; };
extern "C" int func_0893B0F4(S1* p0, int p1){ if (p1 != 0) { return 0; } if ((p0->f50 & 0x80) == 0) { return 0; } p0->f34 = 0x1; return 0; }
