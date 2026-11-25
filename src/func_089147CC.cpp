/* 0x089147CC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; int fC; int f10; int f14; int f18; };
extern "C" void func_089147CC(int p0, S1* p1){ p1->f4 = 0; p1->f8 = 0; p1->fC = 0x12; p1->f10 = 0x14; p1->f14 = 0x13; p1->f18 = 0x11; }
