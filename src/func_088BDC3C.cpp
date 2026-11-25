/* 0x088BDC3C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x190]; int f190; int f194; };
extern "C" S1* D_08A293E8;
extern "C" void func_088BDC3C(int p0, int p1){ if (D_08A293E8 == 0) { return; } D_08A293E8->f190 = p0; D_08A293E8->f194 = p1; return; }
