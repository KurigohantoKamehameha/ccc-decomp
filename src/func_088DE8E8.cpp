/* 0x088DE8E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x160]; int f160; int f164; };
extern "C" S1* func_088DB760();
extern "C" void func_088DE8E8(void){ S1* r0 = func_088DB760(); if (r0 == 0) { return; } r0->f160 = -1; r0->f164 = -1; return; }
