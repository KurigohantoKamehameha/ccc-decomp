/* 0x08915708 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x30]; int f30; };
extern "C" void func_08915708(int p0, S1* p1){ p1->f30 = 0x7; }
