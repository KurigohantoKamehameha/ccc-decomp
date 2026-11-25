/* 0x088BD644 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x50]; int f50; };
extern "C" S1* D_08A293E0;
extern "C" void func_088BD644(void){ if (D_08A293E0 == 0) { return; } D_08A293E0->f50 = 0xC; return; }
