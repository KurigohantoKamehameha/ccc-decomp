/* 0x08944130 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1C8]; int f1C8; int f1CC; int f1D0; };
extern "C" S1 D_08B6C790;
extern "C" void func_08944130(void){ D_08B6C790.f1C8 = 0; D_08B6C790.f1CC = 0; D_08B6C790.f1D0 = 0; }
